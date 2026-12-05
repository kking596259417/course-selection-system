#include "domain/Enrollment.h"

#include <utility>

#include "domain/Exceptions.h"

namespace css {

Enrollment::Enrollment(int id, std::string studentId, int taskId,
                       EnrollmentStatus status, std::optional<double> score,
                       std::string selectedAt)
    : id_(id),
      studentId_(std::move(studentId)),
      taskId_(taskId),
      status_(status),
      score_(score),
      selectedAt_(std::move(selectedAt)) {
    if (studentId_.empty()) {
        throw DomainException("选课记录必须关联学生");
    }
    if (taskId_ <= 0) {
        throw DomainException("选课记录必须关联教学任务");
    }
    if (status_ == EnrollmentStatus::Graded && !score_.has_value()) {
        throw DomainException("已评成绩的选课记录必须包含成绩");
    }
    if (score_.has_value() && (*score_ < 0.0 || *score_ > 100.0)) {
        throw DomainException("成绩必须在 0-100 之间");
    }
}

void Enrollment::drop() {
    if (status_ == EnrollmentStatus::Dropped) {
        throw DomainException("该选课记录已经退课");
    }
    if (status_ == EnrollmentStatus::Graded) {
        throw DomainException("已评定成绩的课程不能退课");
    }
    status_ = EnrollmentStatus::Dropped;
}

void Enrollment::assignGrade(double score) {
    if (status_ == EnrollmentStatus::Dropped) {
        throw DomainException("已退课的记录不能评定成绩");
    }
    if (score < 0.0 || score > 100.0) {
        throw DomainException("成绩必须在 0-100 之间");
    }
    score_ = score;
    status_ = EnrollmentStatus::Graded;
}

std::string enrollmentStatusToString(EnrollmentStatus status) {
    switch (status) {
        case EnrollmentStatus::Selected:
            return "SELECTED";
        case EnrollmentStatus::Dropped:
            return "DROPPED";
        case EnrollmentStatus::Graded:
            return "GRADED";
    }
    return "SELECTED";
}

EnrollmentStatus enrollmentStatusFromString(const std::string& value) {
    if (value == "DROPPED") {
        return EnrollmentStatus::Dropped;
    }
    if (value == "GRADED") {
        return EnrollmentStatus::Graded;
    }
    if (value == "SELECTED") {
        return EnrollmentStatus::Selected;
    }
    throw DomainException("未知的选课状态: " + value);
}

}  // namespace css

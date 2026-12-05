#pragma once

#include <optional>
#include <string>

namespace css {

enum class EnrollmentStatus { Selected, Dropped, Graded };

/// 选课记录实体，同时记录成绩。
class Enrollment {
public:
    Enrollment(int id, std::string studentId, int taskId,
               EnrollmentStatus status, std::optional<double> score,
               std::string selectedAt);

    int id() const noexcept { return id_; }
    const std::string& studentId() const noexcept { return studentId_; }
    int taskId() const noexcept { return taskId_; }
    EnrollmentStatus status() const noexcept { return status_; }
    const std::optional<double>& score() const noexcept { return score_; }
    const std::string& selectedAt() const noexcept { return selectedAt_; }

    /// 是否仍占用选课名额（已选或已评成绩均占用，已退课不占用）。
    bool isActive() const noexcept { return status_ != EnrollmentStatus::Dropped; }
    bool isGraded() const noexcept { return status_ == EnrollmentStatus::Graded; }

    /// 学生退课：只有“已选”状态允许退课。
    void drop();

    /// 教师评定/修改成绩：成绩必须在 0-100 之间，已退课记录不能评分。
    void assignGrade(double score);

    /// 持久化层回填主键和选课时间。
    void setId(int id) noexcept { id_ = id; }
    void setSelectedAt(std::string selectedAt) {
        selectedAt_ = std::move(selectedAt);
    }

private:
    int id_;
    std::string studentId_;
    int taskId_;
    EnrollmentStatus status_;
    std::optional<double> score_;
    std::string selectedAt_;
};

std::string enrollmentStatusToString(EnrollmentStatus status);
EnrollmentStatus enrollmentStatusFromString(const std::string& value);

}  // namespace css

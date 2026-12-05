#pragma once

#include <string>

#include "domain/Schedule.h"

namespace css {

/// 教学任务（开课班）：某位教师在某个学期讲授一门课程的具体安排。
class TeachingTask {
public:
    TeachingTask(int id, std::string courseCode, std::string teacherId,
                 std::string semester, int capacity, Schedule schedule,
                 std::string classroom);

    int id() const noexcept { return id_; }
    const std::string& courseCode() const noexcept { return courseCode_; }
    const std::string& teacherId() const noexcept { return teacherId_; }
    const std::string& semester() const noexcept { return semester_; }
    int capacity() const noexcept { return capacity_; }
    const Schedule& schedule() const noexcept { return schedule_; }
    const std::string& classroom() const noexcept { return classroom_; }

    /// 给定当前已选人数，判断是否还有名额。
    bool hasSeat(int selectedCount) const noexcept {
        return selectedCount < capacity_;
    }

    /// 同一学期且上课时间重叠则认为冲突（用于教师、教室和学生的排课冲突检查）。
    bool conflictsWith(const TeachingTask& other) const noexcept {
        return semester_ == other.semester_ &&
               schedule_.overlaps(other.schedule_);
    }

    /// 持久化层在 INSERT 成功后回填主键。
    void setId(int id) noexcept { id_ = id; }

private:
    int id_;
    std::string courseCode_;
    std::string teacherId_;
    std::string semester_;
    int capacity_;
    Schedule schedule_;
    std::string classroom_;
};

}  // namespace css

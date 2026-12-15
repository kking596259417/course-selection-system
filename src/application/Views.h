#pragma once

#include <string>

#include "domain/Enrollment.h"
#include "domain/TeachingTask.h"

namespace css {

/// 面向表现层的教学任务视图，组合了课程名、教师名和当前已选人数。
struct TaskView {
    TeachingTask task;
    std::string courseName;
    std::string teacherName;
    int enrolledCount = 0;
};

/// 面向表现层的选课记录视图，组合了学生、课程、教师和时间信息。
struct EnrollmentView {
    Enrollment enrollment;
    std::string courseName;
    std::string teacherName;
    std::string studentName;
    std::string scheduleText;
};

}  // namespace css

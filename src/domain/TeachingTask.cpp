#include "domain/TeachingTask.h"

#include <utility>

#include "domain/Exceptions.h"

namespace css {

TeachingTask::TeachingTask(int id, std::string courseCode, std::string teacherId,
                           std::string semester, int capacity,
                           Schedule schedule, std::string classroom)
    : id_(id),
      courseCode_(std::move(courseCode)),
      teacherId_(std::move(teacherId)),
      semester_(std::move(semester)),
      capacity_(capacity),
      schedule_(std::move(schedule)),
      classroom_(std::move(classroom)) {
    if (courseCode_.empty()) {
        throw DomainException("教学任务必须关联课程");
    }
    if (teacherId_.empty()) {
        throw DomainException("教学任务必须指定授课教师");
    }
    if (semester_.empty()) {
        throw DomainException("教学任务必须指定学期");
    }
    if (capacity_ <= 0) {
        throw DomainException("教学任务容量必须大于 0");
    }
    if (classroom_.empty()) {
        throw DomainException("教学任务必须指定教室");
    }
}

}  // namespace css

#include "domain/Student.h"

#include <utility>

#include "domain/Exceptions.h"

namespace css {

Student::Student(std::string id, std::string name, std::string major, int grade,
                 std::string className)
    : Person(std::move(id), std::move(name)),
      major_(std::move(major)),
      grade_(grade),
      className_(std::move(className)) {
    if (major_.empty()) {
        throw DomainException("学生专业不能为空");
    }
    if (className_.empty()) {
        throw DomainException("学生班级不能为空");
    }
    if (grade_ < 2000 || grade_ > 2100) {
        throw DomainException("学生年级不合法");
    }
}

}  // namespace css

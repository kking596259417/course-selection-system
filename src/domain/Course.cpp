#include "domain/Course.h"

#include <utility>

#include "domain/Exceptions.h"

namespace css {

Course::Course(std::string code, std::string name, double credits, int hours,
               std::string department, std::string description)
    : code_(std::move(code)),
      name_(std::move(name)),
      credits_(credits),
      hours_(hours),
      department_(std::move(department)),
      description_(std::move(description)) {
    if (code_.empty()) {
        throw DomainException("课程代码不能为空");
    }
    if (name_.empty()) {
        throw DomainException("课程名称不能为空");
    }
    if (credits_ <= 0.0) {
        throw DomainException("课程学分必须大于 0");
    }
    if (hours_ <= 0) {
        throw DomainException("课程学时必须大于 0");
    }
    if (department_.empty()) {
        throw DomainException("开课院系不能为空");
    }
}

}  // namespace css

#include "domain/Teacher.h"

#include <utility>

#include "domain/Exceptions.h"

namespace css {

Teacher::Teacher(std::string id, std::string name, std::string title,
                 std::string department)
    : Person(std::move(id), std::move(name)),
      title_(std::move(title)),
      department_(std::move(department)) {
    if (title_.empty()) {
        throw DomainException("教师职称不能为空");
    }
    if (department_.empty()) {
        throw DomainException("教师所属院系不能为空");
    }
}

}  // namespace css

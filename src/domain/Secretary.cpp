#include "domain/Secretary.h"

#include <utility>

#include "domain/Exceptions.h"

namespace css {

Secretary::Secretary(std::string id, std::string name, std::string department)
    : Person(std::move(id), std::move(name)),
      department_(std::move(department)) {
    if (department_.empty()) {
        throw DomainException("教学秘书所属部门不能为空");
    }
}

}  // namespace css

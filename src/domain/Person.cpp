#include "domain/Person.h"

#include <utility>

#include "domain/Exceptions.h"

namespace css {

Person::Person(std::string id, std::string name)
    : id_(std::move(id)), name_(std::move(name)) {
    if (id_.empty()) {
        throw DomainException("人员编号不能为空");
    }
    if (name_.empty()) {
        throw DomainException("人员姓名不能为空");
    }
}

}  // namespace css

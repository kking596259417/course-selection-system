#pragma once

#include "domain/Person.h"

namespace css {

/// 教师实体。
class Teacher : public Person {
public:
    Teacher(std::string id, std::string name, std::string title,
            std::string department);

    const std::string& title() const noexcept { return title_; }
    const std::string& department() const noexcept { return department_; }

    std::string roleName() const override { return "教师"; }

private:
    std::string title_;
    std::string department_;
};

}  // namespace css

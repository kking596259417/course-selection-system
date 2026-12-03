#pragma once

#include "domain/Person.h"

namespace css {

/// 教学秘书实体，负责维护课程、人员和教学任务。
class Secretary : public Person {
public:
    Secretary(std::string id, std::string name, std::string department);

    const std::string& department() const noexcept { return department_; }

    std::string roleName() const override { return "教学秘书"; }

private:
    std::string department_;
};

}  // namespace css

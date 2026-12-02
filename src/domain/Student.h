#pragma once

#include "domain/Person.h"

namespace css {

/// 学生实体。
class Student : public Person {
public:
    Student(std::string id, std::string name, std::string major, int grade,
            std::string className);

    const std::string& major() const noexcept { return major_; }
    int grade() const noexcept { return grade_; }
    const std::string& className() const noexcept { return className_; }

    std::string roleName() const override { return "学生"; }

private:
    std::string major_;
    int grade_;
    std::string className_;
};

}  // namespace css

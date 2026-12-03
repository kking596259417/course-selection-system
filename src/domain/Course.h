#pragma once

#include <string>

namespace css {

/// 课程实体（课程目录中的一门课程）。
class Course {
public:
    Course(std::string code, std::string name, double credits, int hours,
           std::string department, std::string description);

    const std::string& code() const noexcept { return code_; }
    const std::string& name() const noexcept { return name_; }
    double credits() const noexcept { return credits_; }
    int hours() const noexcept { return hours_; }
    const std::string& department() const noexcept { return department_; }
    const std::string& description() const noexcept { return description_; }

private:
    std::string code_;
    std::string name_;
    double credits_;
    int hours_;
    std::string department_;
    std::string description_;
};

}  // namespace css

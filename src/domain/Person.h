#pragma once

#include <string>

namespace css {

/// 人员抽象基类，封装所有角色共有的编号和姓名。
class Person {
public:
    Person(std::string id, std::string name);
    virtual ~Person() = default;

    const std::string& id() const noexcept { return id_; }
    const std::string& name() const noexcept { return name_; }

    /// 返回角色中文名称，由具体子类实现。
    virtual std::string roleName() const = 0;

private:
    std::string id_;
    std::string name_;
};

}  // namespace css

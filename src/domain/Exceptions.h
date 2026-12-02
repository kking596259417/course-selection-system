#pragma once

#include <stdexcept>
#include <string>

namespace css {

/// 领域规则被违反时抛出的异常。
class DomainException : public std::runtime_error {
public:
    explicit DomainException(const std::string& message)
        : std::runtime_error(message) {}
};

/// 数据持久化失败时抛出的异常。
class PersistenceException : public std::runtime_error {
public:
    explicit PersistenceException(const std::string& message)
        : std::runtime_error(message) {}
};

}  // namespace css

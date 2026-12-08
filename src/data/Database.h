#pragma once

#include <libpq-fe.h>

#include <optional>
#include <string>
#include <vector>

namespace css {

/// 数据库连接配置，支持通过环境变量覆盖默认值。
struct DbConfig {
    std::string host = "127.0.0.1";
    int port = 5432;
    std::string dbname = "course_selection";
    std::string user = "course_user";
    std::string password = "course_pass";
    std::string conninfo;  // 非空时直接作为 libpq 连接串使用

    static DbConfig fromEnvironment();
};

using DbRow = std::vector<std::optional<std::string>>;

/// PostgreSQL 连接的 RAII 封装，统一处理参数化查询和错误转换。
class Database {
public:
    explicit Database(const DbConfig& config);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    /// 执行可包含多条语句的 SQL 脚本（用于建表）。
    void execScript(const std::string& sql);

    /// 执行带参数的 SQL 并返回结果行；参数为 nullopt 时绑定 SQL NULL。
    std::vector<DbRow> query(
        const std::string& sql,
        const std::vector<std::optional<std::string>>& params = {});

    /// 执行不返回结果集的写操作（INSERT/UPDATE/DELETE）。
    void execute(const std::string& sql,
                 const std::vector<std::optional<std::string>>& params = {});

private:
    PGconn* conn_;
};

}  // namespace css

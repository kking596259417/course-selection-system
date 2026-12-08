#include "data/Database.h"

#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <utility>

#include "domain/Exceptions.h"

namespace css {
namespace {

void ignoreNotice(void* /*arg*/, const char* /*message*/) {}

std::string envOr(const char* name, const std::string& fallback) {
    const char* value = std::getenv(name);
    if (value == nullptr || *value == '\0') {
        return fallback;
    }
    return value;
}

[[noreturn]] void throwPgError(PGconn* conn, PGresult* result,
                               const std::string& context) {
    std::string detail;
    if (result != nullptr) {
        detail = PQresultErrorMessage(result);
    }
    if (detail.empty()) {
        detail = PQerrorMessage(conn);
    }
    if (result != nullptr) {
        PQclear(result);
    }
    throw PersistenceException(context + ": " + detail);
}

}  // namespace

DbConfig DbConfig::fromEnvironment() {
    DbConfig config;
    config.conninfo = envOr("COURSE_DB_CONNINFO", "");
    if (!config.conninfo.empty()) {
        return config;
    }
    config.host = envOr("COURSE_DB_HOST", config.host);
    const std::string portText = envOr("COURSE_DB_PORT", "5432");
    try {
        config.port = std::stoi(portText);
    } catch (const std::exception&) {
        throw PersistenceException("COURSE_DB_PORT 不是合法端口: " + portText);
    }
    config.dbname = envOr("COURSE_DB_NAME", config.dbname);
    config.user = envOr("COURSE_DB_USER", config.user);
    config.password = envOr("COURSE_DB_PASSWORD", config.password);
    return config;
}

Database::Database(const DbConfig& config) : conn_(nullptr) {
    if (!config.conninfo.empty()) {
        conn_ = PQconnectdb(config.conninfo.c_str());
    } else {
        const std::string portText = std::to_string(config.port);
        const char* keys[] = {"host", "port", "dbname", "user", "password",
                              nullptr};
        const char* values[] = {config.host.c_str(), portText.c_str(),
                                config.dbname.c_str(), config.user.c_str(),
                                config.password.c_str(), nullptr};
        conn_ = PQconnectdbParams(keys, values, 0);
    }

    if (conn_ == nullptr) {
        throw PersistenceException("无法创建 PostgreSQL 连接对象");
    }
    if (PQstatus(conn_) != CONNECTION_OK) {
        const std::string message = PQerrorMessage(conn_);
        PQfinish(conn_);
        conn_ = nullptr;
        throw PersistenceException("连接 PostgreSQL 失败: " + message);
    }
    // CREATE TABLE IF NOT EXISTS 等语句会产生 NOTICE，终端界面不需要展示这些噪声。
    PQsetNoticeProcessor(conn_, ignoreNotice, nullptr);
}

Database::~Database() {
    if (conn_ != nullptr) {
        PQfinish(conn_);
    }
}

void Database::execScript(const std::string& sql) {
    PGresult* result = PQexec(conn_, sql.c_str());
    if (result == nullptr) {
        throwPgError(conn_, nullptr, "执行 SQL 脚本失败");
    }
    const ExecStatusType status = PQresultStatus(result);
    if (status != PGRES_COMMAND_OK && status != PGRES_TUPLES_OK) {
        throwPgError(conn_, result, "执行 SQL 脚本失败");
    }
    PQclear(result);
}

std::vector<DbRow> Database::query(
    const std::string& sql,
    const std::vector<std::optional<std::string>>& params) {
    std::vector<const char*> values;
    values.reserve(params.size());
    for (const auto& param : params) {
        values.push_back(param.has_value() ? param->c_str() : nullptr);
    }

    PGresult* result =
        PQexecParams(conn_, sql.c_str(), static_cast<int>(params.size()),
                     nullptr, values.data(), nullptr, nullptr, 0);
    if (result == nullptr) {
        throwPgError(conn_, nullptr, "查询失败");
    }
    if (PQresultStatus(result) != PGRES_TUPLES_OK) {
        throwPgError(conn_, result, "查询失败");
    }

    const int rowCount = PQntuples(result);
    const int columnCount = PQnfields(result);
    std::vector<DbRow> rows;
    rows.reserve(static_cast<std::size_t>(rowCount));
    for (int row = 0; row < rowCount; ++row) {
        DbRow valuesInRow;
        valuesInRow.reserve(static_cast<std::size_t>(columnCount));
        for (int column = 0; column < columnCount; ++column) {
            if (PQgetisnull(result, row, column) != 0) {
                valuesInRow.emplace_back(std::nullopt);
            } else {
                valuesInRow.emplace_back(
                    std::string(PQgetvalue(result, row, column),
                                static_cast<std::size_t>(
                                    PQgetlength(result, row, column))));
            }
        }
        rows.push_back(std::move(valuesInRow));
    }
    PQclear(result);
    return rows;
}

void Database::execute(
    const std::string& sql,
    const std::vector<std::optional<std::string>>& params) {
    std::vector<const char*> values;
    values.reserve(params.size());
    for (const auto& param : params) {
        values.push_back(param.has_value() ? param->c_str() : nullptr);
    }

    PGresult* result =
        PQexecParams(conn_, sql.c_str(), static_cast<int>(params.size()),
                     nullptr, values.data(), nullptr, nullptr, 0);
    if (result == nullptr) {
        throwPgError(conn_, nullptr, "执行写操作失败");
    }
    const ExecStatusType status = PQresultStatus(result);
    if (status != PGRES_COMMAND_OK && status != PGRES_TUPLES_OK) {
        throwPgError(conn_, result, "执行写操作失败");
    }
    PQclear(result);
}

}  // namespace css

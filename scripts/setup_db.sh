#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

DB_HOST="${COURSE_DB_HOST:-127.0.0.1}"
DB_PORT="${COURSE_DB_PORT:-5432}"
DB_NAME="${COURSE_DB_NAME:-course_selection}"
DB_USER="${COURSE_DB_USER:-course_user}"
DB_PASSWORD="${COURSE_DB_PASSWORD:-course_pass}"

RESET=0
for arg in "$@"; do
    case "${arg}" in
        --reset)
            RESET=1
            ;;
        -h|--help)
            echo "用法: $0 [--reset]"
            echo "环境变量: COURSE_DB_HOST/PORT/NAME/USER/PASSWORD"
            exit 0
            ;;
        *)
            echo "未知参数: ${arg}" >&2
            exit 2
            ;;
    esac
done

if ! command -v psql >/dev/null 2>&1; then
    echo "未找到 psql，请先安装 PostgreSQL 客户端。" >&2
    exit 1
fi

if ! pg_isready -h "${DB_HOST}" -p "${DB_PORT}" >/dev/null 2>&1; then
    echo "PostgreSQL 未运行或无法连接 ${DB_HOST}:${DB_PORT}，请先启动数据库服务。" >&2
    exit 1
fi

# 选择管理员连接方式。若以 postgres 用户运行则直接连接；
# 否则通过 runuser/sudo 切换到 postgres 用户，便于创建角色和数据库。
if [[ "$(id -un)" == "postgres" ]]; then
    ADMIN=()
elif [[ "${EUID}" -eq 0 ]] && command -v runuser >/dev/null 2>&1; then
    ADMIN=(runuser -u postgres --)
elif command -v sudo >/dev/null 2>&1; then
    ADMIN=(sudo -u postgres)
else
    echo "需要 root 或 postgres 用户来创建数据库角色，或者预先创建好角色和数据库。" >&2
    exit 1
fi

"${ADMIN[@]}" psql -d postgres -v ON_ERROR_STOP=1 \
    -v db_user="${DB_USER}" -v db_password="${DB_PASSWORD}" <<'SQL'
SELECT format('CREATE ROLE %I LOGIN PASSWORD %L', :'db_user', :'db_password')
WHERE NOT EXISTS (SELECT 1 FROM pg_roles WHERE rolname = :'db_user')\gexec
SELECT format('ALTER ROLE %I LOGIN PASSWORD %L', :'db_user', :'db_password')
WHERE EXISTS (SELECT 1 FROM pg_roles WHERE rolname = :'db_user')\gexec
SQL

if ! "${ADMIN[@]}" psql -d postgres -tAc \
    "SELECT 1 FROM pg_database WHERE datname = '${DB_NAME}'" | grep -q 1; then
    "${ADMIN[@]}" createdb -O "${DB_USER}" "${DB_NAME}"
fi

export PGPASSWORD="${DB_PASSWORD}"

if [[ "${RESET}" -eq 1 ]]; then
    psql -h "${DB_HOST}" -p "${DB_PORT}" -U "${DB_USER}" -d "${DB_NAME}" \
        -v ON_ERROR_STOP=1 \
        -c "DROP TABLE IF EXISTS enrollments, teaching_tasks, courses, teachers, students, secretaries CASCADE;" \
        >/dev/null
fi

psql -h "${DB_HOST}" -p "${DB_PORT}" -U "${DB_USER}" -d "${DB_NAME}" \
    -v ON_ERROR_STOP=1 -f "${ROOT_DIR}/sql/schema.sql" >/dev/null
psql -h "${DB_HOST}" -p "${DB_PORT}" -U "${DB_USER}" -d "${DB_NAME}" \
    -v ON_ERROR_STOP=1 -f "${ROOT_DIR}/sql/seed.sql" >/dev/null

echo "数据库初始化完成：${DB_USER}@${DB_HOST}:${DB_PORT}/${DB_NAME}"

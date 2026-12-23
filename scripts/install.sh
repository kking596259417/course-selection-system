#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
PREFIX="${PREFIX:-}"
APPS_DIR="${APPS_DIR:-}"

if [[ -z "${PREFIX}" ]]; then
    if [[ "${EUID}" -eq 0 ]]; then
        PREFIX="/usr/local"
    else
        PREFIX="${HOME}/.local"
    fi
fi

if [[ -z "${APPS_DIR}" ]]; then
    if [[ "${EUID}" -eq 0 && "${PREFIX}" == "/usr/local" ]]; then
        APPS_DIR="/usr/share/applications"
    else
        APPS_DIR="${XDG_DATA_HOME:-${HOME}/.local/share}/applications"
    fi
fi

"${ROOT_DIR}/scripts/build.sh"

BIN_DIR="${PREFIX}/bin"
install -Dm755 "${ROOT_DIR}/build/course-selection" "${BIN_DIR}/course-selection"

DESKTOP_FILE="$(mktemp)"
trap 'rm -f "${DESKTOP_FILE}"' EXIT
sed "s|@EXEC@|${BIN_DIR}/course-selection|g" \
    "${ROOT_DIR}/deploy/course-selection.desktop.in" > "${DESKTOP_FILE}"
install -Dm644 "${DESKTOP_FILE}" "${APPS_DIR}/course-selection.desktop"

if command -v desktop-file-validate >/dev/null 2>&1; then
    desktop-file-validate "${APPS_DIR}/course-selection.desktop"
fi
if command -v update-desktop-database >/dev/null 2>&1; then
    update-desktop-database "${APPS_DIR}" >/dev/null 2>&1 || true
fi

echo "安装完成："
echo "  可执行文件: ${BIN_DIR}/course-selection"
echo "  桌面启动项: ${APPS_DIR}/course-selection.desktop"
echo "请先运行 scripts/setup_db.sh 初始化数据库，然后从系统应用菜单搜索“选课系统”启动。"

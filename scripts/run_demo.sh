#!/usr/bin/env bash
set -euo pipefail

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

if [[ ! -x "${ROOT_DIR}/build/course-selection" ]]; then
    "${ROOT_DIR}/scripts/build.sh"
fi

# 演示前重置演示数据，保证教学任务编号和演示输入中的编号一致。
"${ROOT_DIR}/scripts/setup_db.sh" --reset

"${ROOT_DIR}/build/course-selection" < "${ROOT_DIR}/scripts/demo_input.txt"

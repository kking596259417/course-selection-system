#pragma once

#include "data/ICustodian.h"

namespace css {

/// 写入演示用的人员、课程、教学任务和选课记录（若演示数据已存在则跳过）。
void seedDemoData(ICustodian& custodian);

}  // namespace css

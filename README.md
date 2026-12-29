# 选课系统（软件工程综合实训 1）

一个基于 C++17 实现的高校选课系统，采用**表现层 / 应用逻辑层 / 领域层 / 数据管理层**四层架构，
数据管理层使用**代管者模式（Custodian）+ PostgreSQL** 完成持久化，表现层为终端交互界面。

> 课程：重庆师范大学 2026—2027 学年度第 1 学期《软件工程综合实训 1》  
> 开发小组：张明、李华、王芳（成员姓名与邮箱为示例信息，可按实际小组替换）  
> 最终版本：v1.0.0

## 功能概览

- 学生：查询教学任务、选课、退课、查看我的选课和成绩。
- 教师：查看本人教学任务、查看选课名单、录入或修改成绩、为本人安排教学任务。
- 教学秘书：维护课程、教师、学生信息，安排教学任务（排课）。
- 业务规则：角色权限校验、重复选课校验、容量校验、上课时间冲突校验、教师/教室排课冲突校验、
  成绩范围校验、退课与评分状态约束。
- 持久化：PostgreSQL 表结构与参数化 SQL，应用层通过 `ICustodian` 间接访问数据。
- 可测试性：提供内存代管者 `InMemoryCustodian` 用于单元测试和离线演示。

## 四层架构

![四层架构](doc/images/uml_layered_architecture.png)

| 层次 | 主要类 | 目录 |
| --- | --- | --- |
| 表现层 | `ConsoleUI`、`main.cpp` | `src/presentation/`、`src/main.cpp` |
| 应用逻辑层 | `CourseSelectionController`、`TaskView`、`EnrollmentView` | `src/application/` |
| 领域层 | `Person`、`Student`、`Teacher`、`Secretary`、`Course`、`Schedule`、`TeachingTask`、`Enrollment` | `src/domain/` |
| 数据管理层 | `ICustodian`、`PostgresCustodian`、`InMemoryCustodian`、`Database` | `src/data/` |

完整的 UML 类模型见 [doc/03_UML类模型.md](doc/03_UML类模型.md)。

## 环境依赖

- Linux（已在 Ubuntu 类环境验证）
- g++（支持 C++17）
- CMake 3.16+
- PostgreSQL 服务端与 `libpq` 开发库
- 可选：`desktop-file-utils`（校验桌面启动项）

Ubuntu / Debian 示例：

```bash
sudo apt update
sudo apt install -y build-essential cmake libpq-dev postgresql postgresql-client
sudo systemctl start postgresql
```

## 快速开始

```bash
# 1. 初始化数据库（首次运行）
./scripts/setup_db.sh

# 2. 构建
./scripts/build.sh

# 3. 交互式运行
./build/course-selection

# 4. 一键重置演示数据并回放完整演示脚本
./scripts/run_demo.sh
```

默认数据库配置：

| 配置项 | 默认值 |
| --- | --- |
| 主机 | `127.0.0.1` |
| 端口 | `5432` |
| 数据库 | `course_selection` |
| 用户 | `course_user` |
| 密码 | `course_pass` |

可通过环境变量 `COURSE_DB_HOST`、`COURSE_DB_PORT`、`COURSE_DB_NAME`、
`COURSE_DB_USER`、`COURSE_DB_PASSWORD` 或 `COURSE_DB_CONNINFO` 覆盖。
`scripts/setup_db.sh --reset` 会清空并重建演示表数据。

没有 PostgreSQL 时，可以用内存代管者离线体验：

```bash
./build/course-selection --memory
```

## 演示账号

| 角色 | 编号 | 姓名 |
| --- | --- | --- |
| 学生 | `S2025001` | 张小明 |
| 学生 | `S2025002` | 李小红 |
| 学生 | `S2025003` | 王小明 |
| 教师 | `T001` | 李建国 |
| 教师 | `T002` | 王丽 |
| 教学秘书 | `SEC001` | 陈教务 |

演示输入脚本见 [scripts/demo_input.txt](scripts/demo_input.txt)，完整说明见
[doc/06_部署与运行.md](doc/06_部署与运行.md)。

## 部署到系统应用菜单

```bash
sudo ./scripts/install.sh
```

脚本会构建并安装可执行文件，同时写入系统或用户级 `.desktop` 启动项。
之后在系统应用菜单搜索“选课系统”即可启动（启动项设置 `Terminal=true`，会打开终端运行）。
详见 [doc/06_部署与运行.md](doc/06_部署与运行.md)。

## 测试

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
```

集成测试使用演示输入脚本与 PostgreSQL 真库验证，步骤见
[doc/07_测试报告.md](doc/07_测试报告.md)。

## 目录结构

```text
course-selection-system/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── main.cpp
│   ├── domain/          # 领域实体与业务规则
│   ├── application/     # 应用逻辑控制器、视图对象、演示数据
│   ├── data/            # 代管者接口、PostgreSQL/内存实现、数据库封装
│   └── presentation/    # 终端表现层
├── tests/               # 单元测试
├── sql/                 # 表结构与演示数据
├── scripts/             # 建库、构建、演示、安装脚本
├── deploy/              # 桌面启动项模板
└── doc/                 # 开发文档、UML 图、PPT、展示脚本
```

## Git 版本控制

- `dev`：日常开发分支，源码与 `doc/` 目录都在其中。
- `release`：发布分支，保存最终可交付版本。
- `main`：稳定分支，当前指向最终发布版本。
- 标签 `v1.0.0` 标记最终版本。

分支策略、成员分工和提交统计见 [doc/08_团队分工与版本控制.md](doc/08_团队分工与版本控制.md)。

## 文档索引

| 文档 | 内容 |
| --- | --- |
| [doc/01_需求分析.md](doc/01_需求分析.md) | 角色、用例、功能与非功能需求 |
| [doc/02_业务逻辑说明.md](doc/02_业务逻辑说明.md) | 业务规则、状态模型、交互模型文字说明 |
| [doc/03_UML类模型.md](doc/03_UML类模型.md) | UML 类模型图与模型-代码对应关系 |
| [doc/04_架构设计.md](doc/04_架构设计.md) | 四层架构、代管者模式、关键设计决策 |
| [doc/05_数据库设计.md](doc/05_数据库设计.md) | 表结构、约束、索引与对象映射 |
| [doc/06_部署与运行.md](doc/06_部署与运行.md) | 数据库初始化、构建、应用菜单部署、故障排查 |
| [doc/07_测试报告.md](doc/07_测试报告.md) | 单元测试与 PostgreSQL 集成测试结果 |
| [doc/08_团队分工与版本控制.md](doc/08_团队分工与版本控制.md) | 分工、分支、提交历史 |
| [doc/09_展示与录制脚本.md](doc/09_展示与录制脚本.md) | 幻灯片提纲、演示视频分镜、OBS 录制建议 |

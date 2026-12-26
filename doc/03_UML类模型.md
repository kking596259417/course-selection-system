# 3 UML 类模型

## 3.1 领域层类图

下图为根据业务逻辑抽象出的领域层 UML 类模型，已嵌入源码仓库并在 Word 汇总文档中再次截图嵌入。

![选课系统领域层 UML 类模型](images/uml_class_model.png)

> 源文件：`doc/images/uml_class_model.dot`；同时提供 PNG 与 SVG 版本。
> 图形使用 Graphviz 从 DOT 渲染，字段、方法名与 `src/domain` 中的 C++ 类保持一致。

## 3.2 类的职责

| 类 | 类型 | 职责 | 关键属性/方法 | 代码位置 |
| --- | --- | --- | --- | --- |
| `Person` | 抽象基类 | 抽象学生、教师、教学秘书共有的人员编号和姓名 | `id`、`name`、`roleName()` | `src/domain/Person.h/.cpp` |
| `Student` | 实体类 | 表示学生及其专业、年级、班级 | `major`、`grade`、`className` | `src/domain/Student.h/.cpp` |
| `Teacher` | 实体类 | 表示教师及其职称、院系 | `title`、`department` | `src/domain/Teacher.h/.cpp` |
| `Secretary` | 实体类 | 表示教学秘书及其部门 | `department` | `src/domain/Secretary.h/.cpp` |
| `Course` | 实体类 | 表示课程目录中的课程信息 | `code`、`name`、`credits`、`hours` | `src/domain/Course.h/.cpp` |
| `Schedule` | 值对象 | 封装星期、节次、周次，提供重叠判定和时间描述 | `overlaps()`、`toString()` | `src/domain/Schedule.h/.cpp` |
| `TeachingTask` | 实体类 | 表示一个开课班，关联课程与教师，封装容量和冲突判断 | `capacity`、`schedule`、`hasSeat()`、`conflictsWith()` | `src/domain/TeachingTask.h/.cpp` |
| `Enrollment` | 实体类 | 表示学生选课关系，封装状态迁移和成绩校验 | `status`、`score`、`drop()`、`assignGrade()`、`isActive()` | `src/domain/Enrollment.h/.cpp` |
| `EnrollmentStatus` | 枚举 | 选课记录的三种状态 | `SELECTED`、`DROPPED`、`GRADED` | `src/domain/Enrollment.h` |

## 3.3 关系说明

1. `Student`、`Teacher`、`Secretary` 继承 `Person`，实现对人员共性属性的复用和角色多态
   （`roleName()`）。
2. `TeachingTask` 组合一个 `Schedule` 值对象；时间冲突规则封装在 `Schedule` 中，便于三处业务复用。
3. `TeachingTask` 通过 `courseCode` 关联 `Course`，通过 `teacherId` 关联 `Teacher`。
   领域对象使用标识而不是对象指针保存关联，避免领域层依赖数据访问细节。
4. `Enrollment` 通过 `studentId` 关联 `Student`、通过 `taskId` 关联 `TeachingTask`。
   学生与教学任务之间是多对多关系，`Enrollment` 是带状态和成绩的关联实体。
5. `EnrollmentStatus` 是 `Enrollment` 的状态类型；状态迁移由 `Enrollment` 的方法保证。

## 3.4 模型与代码一致性

| UML 元素 | C++ 实现 | 一致性说明 |
| --- | --- | --- |
| 抽象类 `Person` | `class Person`，纯虚函数 `roleName()` | `Student/Teacher/Secretary` 均重写 `roleName()` |
| 私有属性 | `private` 成员 + 只读 getter | 通过构造函数校验不变量 |
| 值对象 `Schedule` | `Schedule` 类，`overlaps`/`toString` | 学生选课、教师排课、教室排课复用同一实现 |
| 组合关系 | `TeachingTask` 直接持有 `Schedule` 成员 | 生命周期由教学任务管理 |
| 关联关系 | `courseCode`、`teacherId`、`studentId`、`taskId` 字符串/整数标识 | 与数据库外键列一致 |
| 枚举 `EnrollmentStatus` | `enum class EnrollmentStatus` | 数据层映射为 `SELECTED/DROPPED/GRADED` |
| 状态迁移 | `Enrollment::drop()`、`assignGrade()` | 方法内部拒绝非法状态迁移 |
| 容量与冲突行为 | `TeachingTask::hasSeat()`、`conflictsWith()` | 领域层承载规则，不依赖数据库 |

## 3.5 状态模型和交互模型

按照试卷要求，状态模型和交互模型不强制绘制；本项目的文字化说明位于
[02_业务逻辑说明.md](02_业务逻辑说明.md) 第 2.2—2.5 节，包括：

- 学生选课交互流程；
- 教学秘书/教师排课交互流程；
- 教师评课交互流程；
- `Enrollment` 状态机；
- 教学任务可选性判定。

相关代码在实现时也添加了中文注释，例如 `Enrollment::drop()` 对“已评成绩不能退课”的说明、
`TeachingTask::hasSeat()` 对容量的说明、`CourseSelectionController::checkStudentConflict()`
对时间冲突检查的说明。

## 3.6 分层架构中的类关系

类模型不是孤立的：表现层通过控制器调用用例，控制器通过代管者接口加载/保存领域对象，
代管者再把领域对象映射到数据库表。分层依赖关系见
[04_架构设计.md](04_架构设计.md) 中的架构图。

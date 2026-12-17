#include "presentation/ConsoleUI.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

namespace css {
namespace {

const std::string kDefaultSemester = "2026-2027-1";

std::string trim(const std::string& text) {
    std::size_t begin = 0;
    while (begin < text.size() &&
           std::isspace(static_cast<unsigned char>(text[begin])) != 0) {
        ++begin;
    }
    std::size_t end = text.size();
    while (end > begin &&
           std::isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        --end;
    }
    return text.substr(begin, end - begin);
}

std::string statusText(EnrollmentStatus status) {
    switch (status) {
        case EnrollmentStatus::Selected:
            return "已选";
        case EnrollmentStatus::Dropped:
            return "已退课";
        case EnrollmentStatus::Graded:
            return "已评成绩";
    }
    return "未知";
}

std::string scoreText(const std::optional<double>& score) {
    if (!score.has_value()) {
        return "未录入";
    }
    std::ostringstream out;
    out << std::fixed << std::setprecision(1) << *score;
    return out.str();
}

}  // namespace

ConsoleUI::ConsoleUI(CourseSelectionController& controller, std::istream& input,
                     std::ostream& output)
    : controller_(controller), in_(input), out_(output) {}

std::optional<std::string> ConsoleUI::readLine(const std::string& prompt) {
    out_ << prompt << std::flush;
    std::string line;
    if (!std::getline(in_, line)) {
        out_ << "\n";
        return std::nullopt;
    }
    return trim(line);
}

std::optional<std::string> ConsoleUI::readLineWithDefault(
    const std::string& prompt, const std::string& defaultValue) {
    const auto line = readLine(prompt + "[" + defaultValue + "]: ");
    if (!line.has_value()) {
        return std::nullopt;
    }
    return line->empty() ? defaultValue : *line;
}

std::optional<int> ConsoleUI::readInt(const std::string& prompt) {
    while (true) {
        const auto line = readLine(prompt);
        if (!line.has_value()) {
            return std::nullopt;
        }
        try {
            std::size_t parsed = 0;
            const int value = std::stoi(*line, &parsed);
            if (parsed == line->size()) {
                return value;
            }
        } catch (const std::exception&) {
        }
        out_ << "输入无效，请输入整数。\n";
    }
}

std::optional<double> ConsoleUI::readDouble(const std::string& prompt) {
    while (true) {
        const auto line = readLine(prompt);
        if (!line.has_value()) {
            return std::nullopt;
        }
        try {
            std::size_t parsed = 0;
            const double value = std::stod(*line, &parsed);
            if (parsed == line->size()) {
                return value;
            }
        } catch (const std::exception&) {
        }
        out_ << "输入无效，请输入数字。\n";
    }
}

void ConsoleUI::printMainMenu() {
    out_ << "\n========== 软件工程综合实训1 · 选课系统 v1.0 ==========\n"
         << "  1. 学生登录\n"
         << "  2. 教师登录\n"
         << "  3. 教学秘书登录\n"
         << "  0. 退出系统\n"
         << "  (演示账号：学生 S2025001，教师 T001，教学秘书 SEC001)\n"
         << "=========================================================\n";
}

bool ConsoleUI::login(Role role, const std::string& roleLabel) {
    const auto id = readLine("请输入" + roleLabel + "编号: ");
    if (!id.has_value()) {
        return false;
    }
    try {
        controller_.login(role, *id);
        out_ << "登录成功，欢迎 " << controller_.currentUserName() << "！\n";
        return true;
    } catch (const std::exception& error) {
        out_ << "登录失败: " << error.what() << "\n";
        return false;
    }
}

void ConsoleUI::printTasks(const std::vector<TaskView>& tasks) {
    if (tasks.empty()) {
        out_ << "（暂无教学任务）\n";
        return;
    }
    for (const auto& view : tasks) {
        out_ << "  [" << view.task.id() << "] " << view.courseName << "("
             << view.task.courseCode() << ")"
             << " | 教师: " << view.teacherName << "(" << view.task.teacherId()
             << ")"
             << " | 学期: " << view.task.semester()
             << " | 时间: " << view.task.schedule().toString()
             << " | 教室: " << view.task.classroom()
             << " | 已选/容量: " << view.enrolledCount << "/"
             << view.task.capacity() << "\n";
    }
}

void ConsoleUI::printEnrollments(
    const std::vector<EnrollmentView>& enrollments) {
    if (enrollments.empty()) {
        out_ << "（暂无选课记录）\n";
        return;
    }
    for (const auto& view : enrollments) {
        out_ << "  [选课号 " << view.enrollment.id() << "] " << view.courseName
             << " | 教师: " << view.teacherName
             << " | 学生: " << view.studentName
             << " | 时间: " << view.scheduleText
             << " | 状态: " << statusText(view.enrollment.status())
             << " | 成绩: " << scoreText(view.enrollment.score())
             << " | 选课时间: " << view.enrollment.selectedAt() << "\n";
    }
}

void ConsoleUI::printCourses(const std::vector<Course>& courses) {
    if (courses.empty()) {
        out_ << "（暂无课程）\n";
        return;
    }
    for (const auto& course : courses) {
        out_ << "  [" << course.code() << "] " << course.name()
             << " | 学分: " << course.credits()
             << " | 学时: " << course.hours()
             << " | 院系: " << course.department()
             << " | 简介: " << course.description() << "\n";
    }
}

void ConsoleUI::printTeachers(const std::vector<Teacher>& teachers) {
    if (teachers.empty()) {
        out_ << "（暂无教师）\n";
        return;
    }
    for (const auto& teacher : teachers) {
        out_ << "  [" << teacher.id() << "] " << teacher.name()
             << " | 职称: " << teacher.title()
             << " | 院系: " << teacher.department() << "\n";
    }
}

void ConsoleUI::printStudents(const std::vector<Student>& students) {
    if (students.empty()) {
        out_ << "（暂无学生）\n";
        return;
    }
    for (const auto& student : students) {
        out_ << "  [" << student.id() << "] " << student.name()
             << " | 专业: " << student.major()
             << " | 年级: " << student.grade()
             << " | 班级: " << student.className() << "\n";
    }
}

void ConsoleUI::studentLoop() {
    while (true) {
        out_ << "\n---------- 学生菜单："
             << controller_.currentUserName() << " ----------\n"
             << "  1. 查看教学任务\n"
             << "  2. 选课\n"
             << "  3. 退课\n"
             << "  4. 查看我的选课\n"
             << "  5. 查看我的成绩\n"
             << "  0. 退出登录\n";
        const auto choice = readLine("请选择: ");
        if (!choice.has_value()) {
            return;
        }
        if (*choice == "0") {
            return;
        }
        try {
            if (*choice == "1") {
                printTasks(controller_.listCurrentStudentTasks());
            } else if (*choice == "2") {
                printTasks(controller_.listCurrentStudentTasks());
                const auto taskId = readInt("请输入教学任务编号: ");
                if (!taskId.has_value()) {
                    return;
                }
                const Enrollment enrollment = controller_.enroll(*taskId);
                out_ << "选课成功，选课号: " << enrollment.id() << "\n";
            } else if (*choice == "3") {
                const auto enrollments =
                    controller_.listCurrentStudentEnrollments();
                printEnrollments(enrollments);
                const auto enrollmentId = readInt("请输入要退选的选课号: ");
                if (!enrollmentId.has_value()) {
                    return;
                }
                controller_.drop(*enrollmentId);
                out_ << "退课成功\n";
            } else if (*choice == "4") {
                printEnrollments(
                    controller_.listCurrentStudentEnrollments());
            } else if (*choice == "5") {
                printEnrollments(controller_.listCurrentStudentGrades());
            } else {
                out_ << "无效选择，请重新输入。\n";
            }
        } catch (const std::exception& error) {
            out_ << "操作失败: " << error.what() << "\n";
        }
    }
}

void ConsoleUI::createTaskFlow(bool needTeacherId) {
    out_ << "可选课程：\n";
    printCourses(controller_.listCourses());
    const auto courseCode = readLine("请输入课程代码: ");
    if (!courseCode.has_value()) {
        return;
    }

    std::string teacherId;
    if (needTeacherId) {
        out_ << "可选教师：\n";
        printTeachers(controller_.listTeachers());
        const auto input = readLine("请输入授课教师编号: ");
        if (!input.has_value()) {
            return;
        }
        teacherId = *input;
    }

    const auto semester =
        readLineWithDefault("请输入学期: ", kDefaultSemester);
    if (!semester.has_value()) {
        return;
    }
    const auto capacity = readInt("请输入容量: ");
    if (!capacity.has_value()) {
        return;
    }
    const auto weekday = readInt("请输入上课星期(1-7): ");
    if (!weekday.has_value()) {
        return;
    }
    const auto startPeriod = readInt("请输入开始节次: ");
    if (!startPeriod.has_value()) {
        return;
    }
    const auto endPeriod = readInt("请输入结束节次: ");
    if (!endPeriod.has_value()) {
        return;
    }
    const auto startWeek = readInt("请输入开始周: ");
    if (!startWeek.has_value()) {
        return;
    }
    const auto endWeek = readInt("请输入结束周: ");
    if (!endWeek.has_value()) {
        return;
    }
    const auto classroom = readLine("请输入教室: ");
    if (!classroom.has_value()) {
        return;
    }

    const Schedule schedule(*weekday, *startPeriod, *endPeriod, *startWeek,
                            *endWeek);
    const int taskId = controller_.createTeachingTask(
        *courseCode, teacherId, *semester, *capacity, schedule, *classroom);
    out_ << "排课成功，教学任务编号: " << taskId << "\n";
}

void ConsoleUI::teacherLoop() {
    while (true) {
        out_ << "\n---------- 教师菜单："
             << controller_.currentUserName() << " ----------\n"
             << "  1. 查看我的教学任务\n"
             << "  2. 查看教学任务选课名单\n"
             << "  3. 录入/修改成绩\n"
             << "  4. 新增我的教学任务(排课)\n"
             << "  0. 退出登录\n";
        const auto choice = readLine("请选择: ");
        if (!choice.has_value()) {
            return;
        }
        if (*choice == "0") {
            return;
        }
        try {
            if (*choice == "1") {
                printTasks(controller_.listCurrentTeacherTasks());
            } else if (*choice == "2") {
                printTasks(controller_.listCurrentTeacherTasks());
                const auto taskId = readInt("请输入教学任务编号: ");
                if (!taskId.has_value()) {
                    return;
                }
                printEnrollments(controller_.listEnrollmentsForTask(*taskId));
            } else if (*choice == "3") {
                printTasks(controller_.listCurrentTeacherTasks());
                const auto taskId = readInt("请输入教学任务编号: ");
                if (!taskId.has_value()) {
                    return;
                }
                const auto enrollments =
                    controller_.listEnrollmentsForTask(*taskId);
                if (enrollments.empty()) {
                    out_ << "该教学任务暂无选课学生。\n";
                    continue;
                }
                printEnrollments(enrollments);
                const auto enrollmentId = readInt("请输入要评分的选课号: ");
                if (!enrollmentId.has_value()) {
                    return;
                }
                const auto score = readDouble("请输入成绩(0-100): ");
                if (!score.has_value()) {
                    return;
                }
                controller_.grade(*enrollmentId, *score);
                out_ << "成绩录入成功\n";
            } else if (*choice == "4") {
                createTaskFlow(false);
            } else {
                out_ << "无效选择，请重新输入。\n";
            }
        } catch (const std::exception& error) {
            out_ << "操作失败: " << error.what() << "\n";
        }
    }
}

void ConsoleUI::secretaryLoop() {
    while (true) {
        out_ << "\n---------- 教学秘书菜单："
             << controller_.currentUserName() << " ----------\n"
             << "  1. 查看课程列表\n"
             << "  2. 新增课程\n"
             << "  3. 查看教师列表\n"
             << "  4. 新增教师\n"
             << "  5. 查看学生列表\n"
             << "  6. 新增学生\n"
             << "  7. 查看教学任务\n"
             << "  8. 安排教学任务(排课)\n"
             << "  0. 退出登录\n";
        const auto choice = readLine("请选择: ");
        if (!choice.has_value()) {
            return;
        }
        if (*choice == "0") {
            return;
        }
        try {
            if (*choice == "1") {
                printCourses(controller_.listCourses());
            } else if (*choice == "2") {
                const auto code = readLine("课程代码: ");
                const auto name = readLine("课程名称: ");
                const auto credits = readDouble("学分: ");
                const auto hours = readInt("学时: ");
                const auto department = readLine("开课院系: ");
                const auto description = readLine("课程简介: ");
                if (!code.has_value() || !name.has_value() ||
                    !credits.has_value() || !hours.has_value() ||
                    !department.has_value() || !description.has_value()) {
                    return;
                }
                controller_.addCourse(Course(*code, *name, *credits, *hours,
                                             *department, *description));
                out_ << "课程添加成功\n";
            } else if (*choice == "3") {
                printTeachers(controller_.listTeachers());
            } else if (*choice == "4") {
                const auto id = readLine("教师编号: ");
                const auto name = readLine("教师姓名: ");
                const auto title = readLine("职称: ");
                const auto department = readLine("所属院系: ");
                if (!id.has_value() || !name.has_value() ||
                    !title.has_value() || !department.has_value()) {
                    return;
                }
                controller_.addTeacher(
                    Teacher(*id, *name, *title, *department));
                out_ << "教师添加成功\n";
            } else if (*choice == "5") {
                printStudents(controller_.listStudents());
            } else if (*choice == "6") {
                const auto id = readLine("学生编号: ");
                const auto name = readLine("学生姓名: ");
                const auto major = readLine("专业: ");
                const auto grade = readInt("入学年级(如 2025): ");
                const auto className = readLine("班级: ");
                if (!id.has_value() || !name.has_value() ||
                    !major.has_value() || !grade.has_value() ||
                    !className.has_value()) {
                    return;
                }
                controller_.addStudent(
                    Student(*id, *name, *major, *grade, *className));
                out_ << "学生添加成功\n";
            } else if (*choice == "7") {
                printTasks(controller_.listAllTaskViews());
            } else if (*choice == "8") {
                createTaskFlow(true);
            } else {
                out_ << "无效选择，请重新输入。\n";
            }
        } catch (const std::exception& error) {
            out_ << "操作失败: " << error.what() << "\n";
        }
    }
}

int ConsoleUI::run() {
    out_ << "欢迎使用选课系统。\n";
    while (true) {
        printMainMenu();
        const auto choice = readLine("请选择: ");
        if (!choice.has_value()) {
            out_ << "已退出系统。\n";
            return 0;
        }
        if (*choice == "0") {
            out_ << "感谢使用，再见！\n";
            return 0;
        }
        if (*choice == "1") {
            if (login(Role::Student, "学生")) {
                studentLoop();
                controller_.logout();
            }
        } else if (*choice == "2") {
            if (login(Role::Teacher, "教师")) {
                teacherLoop();
                controller_.logout();
            }
        } else if (*choice == "3") {
            if (login(Role::Secretary, "教学秘书")) {
                secretaryLoop();
                controller_.logout();
            }
        } else {
            out_ << "无效选择，请重新输入。\n";
        }
    }
}

}  // namespace css

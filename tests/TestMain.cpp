#include <functional>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "application/CourseSelectionController.h"
#include "application/DemoData.h"
#include "data/InMemoryCustodian.h"
#include "domain/Exceptions.h"

namespace {

int g_failures = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cerr << "  FAIL: " << #condition << " (line " << __LINE__   \
                      << ")\n";                                              \
            ++g_failures;                                                    \
        }                                                                    \
    } while (false)

#define CHECK_THROWS(expression)                                             \
    do {                                                                     \
        bool threw = false;                                                  \
        try {                                                                \
            expression;                                                      \
        } catch (const std::exception&) {                                    \
            threw = true;                                                    \
        }                                                                    \
        if (!threw) {                                                        \
            std::cerr << "  FAIL: expected exception: " << #expression       \
                      << " (line " << __LINE__ << ")\n";                     \
            ++g_failures;                                                    \
        }                                                                    \
    } while (false)

void run(const std::string& name, const std::function<void()>& test) {
    const int before = g_failures;
    std::cout << "[ RUN  ] " << name << "\n";
    try {
        test();
    } catch (const std::exception& error) {
        std::cerr << "  FAIL: unexpected exception: " << error.what() << "\n";
        ++g_failures;
    }
    if (g_failures == before) {
        std::cout << "[  OK  ] " << name << "\n";
    } else {
        std::cout << "[ FAIL ] " << name << "\n";
    }
}

int findEnrollmentId(css::ICustodian& custodian, const std::string& studentId,
                     int taskId) {
    for (const auto& enrollment : custodian.listEnrollmentsByStudent(studentId)) {
        if (enrollment.taskId() == taskId && enrollment.isActive()) {
            return enrollment.id();
        }
    }
    return -1;
}

}  // namespace

int main() {
    using namespace css;

    run("Schedule 重叠判断与非法值校验", [] {
        const Schedule first(1, 1, 2, 1, 16);
        const Schedule overlap(1, 2, 3, 8, 16);
        const Schedule differentDay(2, 1, 2, 1, 16);
        const Schedule differentPeriod(1, 3, 4, 1, 16);
        const Schedule differentWeek(1, 1, 2, 17, 18);

        CHECK(first.overlaps(overlap));
        CHECK(!first.overlaps(differentDay));
        CHECK(!first.overlaps(differentPeriod));
        CHECK(!first.overlaps(differentWeek));
        CHECK_THROWS(Schedule(0, 1, 2, 1, 16));
        CHECK_THROWS(Schedule(1, 3, 2, 1, 16));
        CHECK_THROWS(Schedule(1, 1, 2, 0, 16));
        CHECK_THROWS(Schedule(1, 1, 2, 10, 9));
    });

    run("Enrollment 状态迁移与成绩校验", [] {
        Enrollment enrollment(1, "S2025001", 1, EnrollmentStatus::Selected,
                             std::nullopt, "2026-12-01 10:00:00");
        CHECK(enrollment.isActive());
        CHECK(!enrollment.isGraded());
        enrollment.assignGrade(88.5);
        CHECK(enrollment.isGraded());
        CHECK(enrollment.score().has_value());
        CHECK(*enrollment.score() == 88.5);
        CHECK_THROWS(enrollment.drop());
        CHECK_THROWS(enrollment.assignGrade(-1.0));
        CHECK_THROWS(enrollment.assignGrade(101.0));

        Enrollment toDrop(2, "S2025001", 2, EnrollmentStatus::Selected,
                          std::nullopt, "2026-12-01 10:00:00");
        toDrop.drop();
        CHECK(!toDrop.isActive());
        CHECK_THROWS(toDrop.assignGrade(80.0));
        CHECK_THROWS(toDrop.drop());
    });

    run("TeachingTask 容量与冲突判断", [] {
        const TeachingTask task(1, "CS101", "T001", "2026-2027-1", 2,
                                Schedule(1, 1, 2, 1, 16), "A101");
        CHECK(task.hasSeat(0));
        CHECK(task.hasSeat(1));
        CHECK(!task.hasSeat(2));

        const TeachingTask sameTime(2, "CS201", "T002", "2026-2027-1", 30,
                                    Schedule(1, 2, 3, 8, 16), "B203");
        const TeachingTask anotherSemester(3, "CS201", "T002", "2025-2026-2",
                                           30, Schedule(1, 1, 2, 1, 16),
                                           "B203");
        CHECK(task.conflictsWith(sameTime));
        CHECK(!task.conflictsWith(anotherSemester));
        CHECK_THROWS(TeachingTask(4, "CS101", "T001", "2026-2027-1", 0,
                                  Schedule(1, 1, 2, 1, 16), "A101"));
    });

    run("控制器：登录与角色权限", [] {
        InMemoryCustodian custodian;
        seedDemoData(custodian);
        CourseSelectionController controller(custodian);

        CHECK_THROWS(controller.login(Role::Student, "NOT-EXIST"));
        CHECK(!controller.loggedIn());

        controller.login(Role::Student, "S2025001");
        CHECK(controller.loggedIn());
        CHECK(controller.currentRole() == Role::Student);
        CHECK(controller.currentUserName() == "张小明");
        CHECK_THROWS(controller.addCourse(Course("X999", "非法操作", 1.0, 16,
                                                 "计算机科学学院", "")));
        CHECK_THROWS(controller.grade(1, 90.0));
        controller.logout();
        CHECK(!controller.loggedIn());
    });

    run("控制器：选课、重复选课与时间冲突", [] {
        InMemoryCustodian custodian;
        seedDemoData(custodian);
        CourseSelectionController controller(custodian);
        controller.login(Role::Student, "S2025001");

        const auto tasks = controller.listCurrentStudentTasks();
        CHECK(tasks.size() == 6);

        const Enrollment enrollment = controller.enroll(1);
        CHECK(enrollment.id() > 0);
        CHECK(enrollment.taskId() == 1);
        CHECK(enrollment.status() == EnrollmentStatus::Selected);

        CHECK_THROWS(controller.enroll(1));  // 重复选课
        CHECK_THROWS(controller.enroll(6));  // 与任务 1 时间冲突

        controller.drop(enrollment.id());
        const Enrollment retry = controller.enroll(6);  // 退课后冲突解除
        CHECK(retry.taskId() == 6);
    });

    run("控制器：容量限制与退课释放名额", [] {
        InMemoryCustodian custodian;
        seedDemoData(custodian);
        CourseSelectionController controller(custodian);

        controller.login(Role::Secretary, "SEC001");
        const int taskId = controller.createTeachingTask(
            "CS201", "T002", "2026-2027-1", 1, Schedule(5, 1, 2, 1, 16),
            "D101");
        CHECK(taskId > 0);

        controller.login(Role::Student, "S2025001");
        const Enrollment first = controller.enroll(taskId);
        controller.logout();

        controller.login(Role::Student, "S2025002");
        CHECK_THROWS(controller.enroll(taskId));  // 容量已满
        controller.logout();

        controller.login(Role::Student, "S2025001");
        controller.drop(first.id());
        controller.logout();

        controller.login(Role::Student, "S2025002");
        const Enrollment second = controller.enroll(taskId);
        CHECK(second.taskId() == taskId);
    });

    run("控制器：教师评分与权限隔离", [] {
        InMemoryCustodian custodian;
        seedDemoData(custodian);
        CourseSelectionController controller(custodian);
        const int ownEnrollment =
            findEnrollmentId(custodian, "S2025002", 1);
        const int otherEnrollment =
            findEnrollmentId(custodian, "S2025003", 3);
        CHECK(ownEnrollment > 0);
        CHECK(otherEnrollment > 0);

        controller.login(Role::Teacher, "T001");
        controller.grade(ownEnrollment, 92.0);
        CHECK_THROWS(controller.grade(otherEnrollment, 85.0));
        CHECK_THROWS(controller.grade(ownEnrollment, 120.0));
        controller.logout();

        controller.login(Role::Student, "S2025002");
        const auto grades = controller.listCurrentStudentGrades();
        CHECK(grades.size() == 1);
        CHECK(grades.front().enrollment.score().has_value());
        CHECK(*grades.front().enrollment.score() == 92.0);
    });

    run("控制器：秘书维护数据与教师排课冲突", [] {
        InMemoryCustodian custodian;
        seedDemoData(custodian);
        CourseSelectionController controller(custodian);

        controller.login(Role::Secretary, "SEC001");
        CHECK_THROWS(controller.addCourse(Course("CS101", "重复课程", 4.0, 64,
                                                 "计算机科学学院", "")));
        controller.addCourse(Course("CS999", "编译原理", 3.0, 48,
                                    "计算机科学学院", "扩展课程"));
        controller.addStudent(Student("S2025099", "测试学生", "软件工程",
                                      2025, "软件工程2班"));
        controller.addTeacher(Teacher("T099", "测试教师", "讲师",
                                      "计算机科学学院"));
        controller.logout();
        CHECK(custodian.findCourse("CS999").has_value());
        CHECK(custodian.findStudent("S2025099").has_value());
        CHECK(custodian.findTeacher("T099").has_value());

        controller.login(Role::Teacher, "T001");
        CHECK_THROWS(controller.createTeachingTask(
            "CS201", "", "2026-2027-1", 30, Schedule(1, 1, 2, 1, 16), "D101"));
        const int newTask = controller.createTeachingTask(
            "CS201", "", "2026-2027-1", 30, Schedule(5, 1, 2, 1, 16), "D101");
        CHECK(newTask > 0);
        CHECK_THROWS(controller.createTeachingTask(
            "CS201", "T002", "2026-2027-1", 30, Schedule(6, 1, 2, 1, 16),
            "D102"));
    });

    if (g_failures != 0) {
        std::cerr << "\n单元测试失败：" << g_failures << " 项\n";
        return 1;
    }
    std::cout << "\n全部单元测试通过。\n";
    return 0;
}

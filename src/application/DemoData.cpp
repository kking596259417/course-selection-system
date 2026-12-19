#include "application/DemoData.h"

#include <optional>

namespace css {

void seedDemoData(ICustodian& custodian) {
    if (custodian.findStudent("S2025001").has_value()) {
        return;
    }

    custodian.saveStudent(
        Student("S2025001", "张小明", "软件工程", 2025, "软件工程1班"));
    custodian.saveStudent(
        Student("S2025002", "李小红", "软件工程", 2025, "软件工程1班"));
    custodian.saveStudent(
        Student("S2025003", "王小明", "计算机科学与技术", 2025, "计科1班"));

    custodian.saveTeacher(
        Teacher("T001", "李建国", "教授", "计算机科学学院"));
    custodian.saveTeacher(
        Teacher("T002", "王丽", "副教授", "计算机科学学院"));
    custodian.saveTeacher(
        Teacher("T003", "刘强", "讲师", "数学科学学院"));

    custodian.saveSecretary(Secretary("SEC001", "陈教务", "教务处"));

    custodian.saveCourse(Course("CS101", "程序设计基础", 4.0, 64,
                                "计算机科学学院",
                                "面向大一新生的程序设计入门课程"));
    custodian.saveCourse(Course("CS201", "数据结构", 4.0, 64,
                                "计算机科学学院",
                                "线性表、树、图等经典数据结构与算法"));
    custodian.saveCourse(Course("MA101", "高等数学", 5.0, 80,
                                "数学科学学院", "一元与多元微积分基础"));
    custodian.saveCourse(Course("SE101", "软件工程导论", 3.0, 48,
                                "计算机科学学院",
                                "软件生命周期、需求、设计与测试方法"));
    custodian.saveCourse(Course("CS301", "数据库原理", 3.0, 48,
                                "计算机科学学院",
                                "关系模型、SQL 与事务管理"));

    const std::string semester = "2026-2027-1";

    TeachingTask task1(0, "CS101", "T001", semester, 40,
                       Schedule(1, 1, 2, 1, 16), "A101");
    TeachingTask task2(0, "CS201", "T002", semester, 35,
                       Schedule(1, 3, 4, 1, 16), "B203");
    TeachingTask task3(0, "MA101", "T003", semester, 60,
                       Schedule(2, 1, 2, 1, 16), "A101");
    TeachingTask task4(0, "SE101", "T002", semester, 30,
                       Schedule(3, 5, 6, 1, 12), "C305");
    TeachingTask task5(0, "CS301", "T001", semester, 40,
                       Schedule(4, 3, 4, 1, 16), "B203");
    TeachingTask task6(0, "CS301", "T003", semester, 50,
                       Schedule(1, 1, 2, 1, 8), "B203");

    const int id1 = custodian.saveTeachingTask(task1);
    const int id2 = custodian.saveTeachingTask(task2);
    const int id3 = custodian.saveTeachingTask(task3);
    custodian.saveTeachingTask(task4);
    custodian.saveTeachingTask(task5);
    custodian.saveTeachingTask(task6);

    Enrollment graded(0, "S2025002", id1, EnrollmentStatus::Graded, 91.5, "");
    custodian.saveEnrollment(graded);
    Enrollment selected(0, "S2025003", id3, EnrollmentStatus::Selected,
                        std::nullopt, "");
    custodian.saveEnrollment(selected);

    (void)id2;
}

}  // namespace css

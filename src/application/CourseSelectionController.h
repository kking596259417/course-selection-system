#pragma once

#include <optional>
#include <string>
#include <vector>

#include "application/Views.h"
#include "data/ICustodian.h"

namespace css {

enum class Role { Student, Teacher, Secretary };

/// 应用逻辑控制器：集中编排用例、校验业务规则，并调用代管者完成持久化。
class CourseSelectionController {
public:
    explicit CourseSelectionController(ICustodian& custodian);

    // ---------- 会话 ----------
    void login(Role role, const std::string& id);
    void logout();
    bool loggedIn() const noexcept;
    Role currentRole() const;
    const std::string& currentUserId() const noexcept;
    std::string currentUserName();

    // ---------- 学生用例 ----------
    std::vector<TaskView> listAllTaskViews(const std::string& semester = "");
    std::vector<TaskView> listCurrentStudentTasks(
        const std::string& semester = "");
    Enrollment enroll(int taskId);
    void drop(int enrollmentId);
    std::vector<EnrollmentView> listCurrentStudentEnrollments();
    std::vector<EnrollmentView> listCurrentStudentGrades();

    // ---------- 基础数据查询 ----------
    std::vector<Course> listCourses();
    std::vector<Teacher> listTeachers();
    std::vector<Student> listStudents();

    // ---------- 教学秘书用例 ----------
    void addCourse(const Course& course);
    void addTeacher(const Teacher& teacher);
    void addStudent(const Student& student);

    // ---------- 教师 / 教学秘书排课 ----------
    int createTeachingTask(const std::string& courseCode,
                           const std::string& teacherId,
                           const std::string& semester, int capacity,
                           const Schedule& schedule,
                           const std::string& classroom);
    std::vector<TaskView> listCurrentTeacherTasks();

    // ---------- 教师评课 ----------
    std::vector<EnrollmentView> listEnrollmentsForTask(int taskId);
    void grade(int enrollmentId, double score);

private:
    void requireLogin() const;
    void requireRole(Role role) const;
    int countActiveEnrollments(int taskId);
    void checkStudentConflict(const std::string& studentId,
                              const TeachingTask& task);
    void checkTeacherConflict(const std::string& teacherId,
                              const TeachingTask& task, int excludeTaskId);
    void checkClassroomConflict(const TeachingTask& task, int excludeTaskId);
    TaskView buildTaskView(const TeachingTask& task);
    EnrollmentView buildEnrollmentView(const Enrollment& enrollment,
                                       const std::string& studentName);
    std::string lookupCourseName(const std::string& courseCode);
    std::string lookupTeacherName(const std::string& teacherId);

    ICustodian& custodian_;
    std::optional<Role> role_;
    std::string currentUserId_;
};

}  // namespace css

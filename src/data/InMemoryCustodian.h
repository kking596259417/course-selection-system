#pragma once

#include <map>
#include <string>
#include <vector>

#include "data/ICustodian.h"

namespace css {

/// 内存代管者，用于单元测试和离线演示，与 PostgreSQL 实现提供完全相同的接口。
class InMemoryCustodian : public ICustodian {
public:
    std::optional<Student> findStudent(const std::string& id) override;
    std::vector<Student> listStudents() override;
    void saveStudent(const Student& student) override;

    std::optional<Teacher> findTeacher(const std::string& id) override;
    std::vector<Teacher> listTeachers() override;
    void saveTeacher(const Teacher& teacher) override;

    std::optional<Secretary> findSecretary(const std::string& id) override;
    std::vector<Secretary> listSecretaries() override;
    void saveSecretary(const Secretary& secretary) override;

    std::optional<Course> findCourse(const std::string& code) override;
    std::vector<Course> listCourses() override;
    void saveCourse(const Course& course) override;

    std::optional<TeachingTask> findTeachingTask(int id) override;
    std::vector<TeachingTask> listTeachingTasks() override;
    int saveTeachingTask(TeachingTask& task) override;

    std::optional<Enrollment> findEnrollment(int id) override;
    std::vector<Enrollment> listEnrollments() override;
    std::vector<Enrollment> listEnrollmentsByStudent(
        const std::string& studentId) override;
    std::vector<Enrollment> listEnrollmentsByTask(int taskId) override;
    void saveEnrollment(Enrollment& enrollment) override;

private:
    std::map<std::string, Student> students_;
    std::map<std::string, Teacher> teachers_;
    std::map<std::string, Secretary> secretaries_;
    std::map<std::string, Course> courses_;
    std::map<int, TeachingTask> tasks_;
    std::map<int, Enrollment> enrollments_;
    int nextTaskId_ = 1;
    int nextEnrollmentId_ = 1;
};

}  // namespace css

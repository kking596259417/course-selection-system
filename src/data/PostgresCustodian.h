#pragma once

#include "data/Database.h"
#include "data/ICustodian.h"

namespace css {

/// PostgreSQL 代管者：负责领域对象与数据库表之间的加载和保存。
class PostgresCustodian : public ICustodian {
public:
    explicit PostgresCustodian(const DbConfig& config);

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
    void ensureSchema();

    Database db_;
};

}  // namespace css

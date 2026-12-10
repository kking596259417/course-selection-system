#pragma once

#include <optional>
#include <string>
#include <vector>

#include "domain/Course.h"
#include "domain/Enrollment.h"
#include "domain/Secretary.h"
#include "domain/Student.h"
#include "domain/Teacher.h"
#include "domain/TeachingTask.h"

namespace css {

/// 代管者模式：应用层只通过该接口读写领域对象，不直接接触 SQL 和数据库连接。
class ICustodian {
public:
    virtual ~ICustodian() = default;

    virtual std::optional<Student> findStudent(const std::string& id) = 0;
    virtual std::vector<Student> listStudents() = 0;
    virtual void saveStudent(const Student& student) = 0;

    virtual std::optional<Teacher> findTeacher(const std::string& id) = 0;
    virtual std::vector<Teacher> listTeachers() = 0;
    virtual void saveTeacher(const Teacher& teacher) = 0;

    virtual std::optional<Secretary> findSecretary(const std::string& id) = 0;
    virtual std::vector<Secretary> listSecretaries() = 0;
    virtual void saveSecretary(const Secretary& secretary) = 0;

    virtual std::optional<Course> findCourse(const std::string& code) = 0;
    virtual std::vector<Course> listCourses() = 0;
    virtual void saveCourse(const Course& course) = 0;

    virtual std::optional<TeachingTask> findTeachingTask(int id) = 0;
    virtual std::vector<TeachingTask> listTeachingTasks() = 0;
    virtual int saveTeachingTask(TeachingTask& task) = 0;

    virtual std::optional<Enrollment> findEnrollment(int id) = 0;
    virtual std::vector<Enrollment> listEnrollments() = 0;
    virtual std::vector<Enrollment> listEnrollmentsByStudent(
        const std::string& studentId) = 0;
    virtual std::vector<Enrollment> listEnrollmentsByTask(int taskId) = 0;
    virtual void saveEnrollment(Enrollment& enrollment) = 0;
};

}  // namespace css

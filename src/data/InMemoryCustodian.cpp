#include "data/InMemoryCustodian.h"

#include <algorithm>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace css {
namespace {

std::string nowText() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm local{};
    localtime_r(&time, &local);
    std::ostringstream out;
    out << std::put_time(&local, "%Y-%m-%d %H:%M:%S");
    return out.str();
}

}  // namespace

std::optional<Student> InMemoryCustodian::findStudent(const std::string& id) {
    const auto it = students_.find(id);
    if (it == students_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::vector<Student> InMemoryCustodian::listStudents() {
    std::vector<Student> result;
    result.reserve(students_.size());
    for (const auto& [id, student] : students_) {
        (void)id;
        result.push_back(student);
    }
    return result;
}

void InMemoryCustodian::saveStudent(const Student& student) {
    students_.insert_or_assign(student.id(), student);
}

std::optional<Teacher> InMemoryCustodian::findTeacher(const std::string& id) {
    const auto it = teachers_.find(id);
    if (it == teachers_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::vector<Teacher> InMemoryCustodian::listTeachers() {
    std::vector<Teacher> result;
    result.reserve(teachers_.size());
    for (const auto& [id, teacher] : teachers_) {
        (void)id;
        result.push_back(teacher);
    }
    return result;
}

void InMemoryCustodian::saveTeacher(const Teacher& teacher) {
    teachers_.insert_or_assign(teacher.id(), teacher);
}

std::optional<Secretary> InMemoryCustodian::findSecretary(const std::string& id) {
    const auto it = secretaries_.find(id);
    if (it == secretaries_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::vector<Secretary> InMemoryCustodian::listSecretaries() {
    std::vector<Secretary> result;
    result.reserve(secretaries_.size());
    for (const auto& [id, secretary] : secretaries_) {
        (void)id;
        result.push_back(secretary);
    }
    return result;
}

void InMemoryCustodian::saveSecretary(const Secretary& secretary) {
    secretaries_.insert_or_assign(secretary.id(), secretary);
}

std::optional<Course> InMemoryCustodian::findCourse(const std::string& code) {
    const auto it = courses_.find(code);
    if (it == courses_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::vector<Course> InMemoryCustodian::listCourses() {
    std::vector<Course> result;
    result.reserve(courses_.size());
    for (const auto& [code, course] : courses_) {
        (void)code;
        result.push_back(course);
    }
    return result;
}

void InMemoryCustodian::saveCourse(const Course& course) {
    courses_.insert_or_assign(course.code(), course);
}

std::optional<TeachingTask> InMemoryCustodian::findTeachingTask(int id) {
    const auto it = tasks_.find(id);
    if (it == tasks_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::vector<TeachingTask> InMemoryCustodian::listTeachingTasks() {
    std::vector<TeachingTask> result;
    result.reserve(tasks_.size());
    for (const auto& [id, task] : tasks_) {
        (void)id;
        result.push_back(task);
    }
    return result;
}

int InMemoryCustodian::saveTeachingTask(TeachingTask& task) {
    if (task.id() == 0) {
        task.setId(nextTaskId_++);
    } else {
        nextTaskId_ = std::max(nextTaskId_, task.id() + 1);
    }
    tasks_.insert_or_assign(task.id(), task);
    return task.id();
}

std::optional<Enrollment> InMemoryCustodian::findEnrollment(int id) {
    const auto it = enrollments_.find(id);
    if (it == enrollments_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::vector<Enrollment> InMemoryCustodian::listEnrollments() {
    std::vector<Enrollment> result;
    result.reserve(enrollments_.size());
    for (const auto& [id, enrollment] : enrollments_) {
        (void)id;
        result.push_back(enrollment);
    }
    return result;
}

std::vector<Enrollment> InMemoryCustodian::listEnrollmentsByStudent(
    const std::string& studentId) {
    std::vector<Enrollment> result;
    for (const auto& [id, enrollment] : enrollments_) {
        (void)id;
        if (enrollment.studentId() == studentId) {
            result.push_back(enrollment);
        }
    }
    return result;
}

std::vector<Enrollment> InMemoryCustodian::listEnrollmentsByTask(int taskId) {
    std::vector<Enrollment> result;
    for (const auto& [id, enrollment] : enrollments_) {
        (void)id;
        if (enrollment.taskId() == taskId) {
            result.push_back(enrollment);
        }
    }
    return result;
}

void InMemoryCustodian::saveEnrollment(Enrollment& enrollment) {
    if (enrollment.id() == 0) {
        enrollment.setId(nextEnrollmentId_++);
        if (enrollment.selectedAt().empty()) {
            enrollment.setSelectedAt(nowText());
        }
    } else {
        nextEnrollmentId_ =
            std::max(nextEnrollmentId_, enrollment.id() + 1);
    }
    enrollments_.insert_or_assign(enrollment.id(), enrollment);
}

}  // namespace css

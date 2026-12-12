#include "data/PostgresCustodian.h"

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "domain/Exceptions.h"

namespace css {
namespace {

const char* kSchemaSql = R"SQL(
CREATE TABLE IF NOT EXISTS students (
    student_id VARCHAR(20) PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    major VARCHAR(50) NOT NULL,
    grade INTEGER NOT NULL CHECK (grade BETWEEN 2000 AND 2100),
    class_name VARCHAR(50) NOT NULL
);

CREATE TABLE IF NOT EXISTS teachers (
    teacher_id VARCHAR(20) PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    title VARCHAR(50) NOT NULL,
    department VARCHAR(50) NOT NULL
);

CREATE TABLE IF NOT EXISTS secretaries (
    secretary_id VARCHAR(20) PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    department VARCHAR(50) NOT NULL
);

CREATE TABLE IF NOT EXISTS courses (
    course_code VARCHAR(20) PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    credits NUMERIC(3,1) NOT NULL CHECK (credits > 0),
    hours INTEGER NOT NULL CHECK (hours > 0),
    department VARCHAR(50) NOT NULL,
    description TEXT NOT NULL DEFAULT ''
);

CREATE TABLE IF NOT EXISTS teaching_tasks (
    task_id SERIAL PRIMARY KEY,
    course_code VARCHAR(20) NOT NULL REFERENCES courses(course_code) ON DELETE RESTRICT,
    teacher_id VARCHAR(20) NOT NULL REFERENCES teachers(teacher_id) ON DELETE RESTRICT,
    semester VARCHAR(20) NOT NULL,
    capacity INTEGER NOT NULL CHECK (capacity > 0),
    weekday INTEGER NOT NULL CHECK (weekday BETWEEN 1 AND 7),
    start_period INTEGER NOT NULL CHECK (start_period BETWEEN 1 AND 14),
    end_period INTEGER NOT NULL CHECK (end_period BETWEEN start_period AND 14),
    start_week INTEGER NOT NULL CHECK (start_week BETWEEN 1 AND 30),
    end_week INTEGER NOT NULL CHECK (end_week BETWEEN start_week AND 30),
    classroom VARCHAR(50) NOT NULL
);

CREATE TABLE IF NOT EXISTS enrollments (
    enrollment_id SERIAL PRIMARY KEY,
    student_id VARCHAR(20) NOT NULL REFERENCES students(student_id) ON DELETE RESTRICT,
    task_id INTEGER NOT NULL REFERENCES teaching_tasks(task_id) ON DELETE CASCADE,
    status VARCHAR(16) NOT NULL CHECK (status IN ('SELECTED', 'DROPPED', 'GRADED')),
    score NUMERIC(5,2) CHECK (score IS NULL OR (score >= 0 AND score <= 100)),
    selected_at TIMESTAMP NOT NULL DEFAULT CURRENT_TIMESTAMP
);

CREATE UNIQUE INDEX IF NOT EXISTS uq_active_enrollment
    ON enrollments(student_id, task_id)
    WHERE status <> 'DROPPED';
)SQL";

std::string text(const DbRow& row, std::size_t column) {
    return row.at(column).value_or("");
}

int integer(const DbRow& row, std::size_t column) {
    return std::stoi(text(row, column));
}

double number(const DbRow& row, std::size_t column) {
    return std::stod(text(row, column));
}

Student rowToStudent(const DbRow& row) {
    return Student(text(row, 0), text(row, 1), text(row, 2), integer(row, 3),
                   text(row, 4));
}

Teacher rowToTeacher(const DbRow& row) {
    return Teacher(text(row, 0), text(row, 1), text(row, 2), text(row, 3));
}

Secretary rowToSecretary(const DbRow& row) {
    return Secretary(text(row, 0), text(row, 1), text(row, 2));
}

Course rowToCourse(const DbRow& row) {
    return Course(text(row, 0), text(row, 1), number(row, 2), integer(row, 3),
                  text(row, 4), text(row, 5));
}

TeachingTask rowToTeachingTask(const DbRow& row) {
    Schedule schedule(integer(row, 5), integer(row, 6), integer(row, 7),
                      integer(row, 8), integer(row, 9));
    return TeachingTask(integer(row, 0), text(row, 1), text(row, 2),
                        text(row, 3), integer(row, 4), schedule, text(row, 10));
}

Enrollment rowToEnrollment(const DbRow& row) {
    std::optional<double> score;
    if (row.at(4).has_value()) {
        score = std::stod(*row.at(4));
    }
    return Enrollment(integer(row, 0), text(row, 1), integer(row, 2),
                      enrollmentStatusFromString(text(row, 3)), score,
                      text(row, 5));
}

std::optional<std::string> optionalNumber(const std::optional<double>& value) {
    if (!value.has_value()) {
        return std::nullopt;
    }
    return std::to_string(*value);
}

std::vector<std::optional<std::string>> taskParams(const TeachingTask& task) {
    return {task.courseCode(),
            task.teacherId(),
            task.semester(),
            std::to_string(task.capacity()),
            std::to_string(task.schedule().weekday()),
            std::to_string(task.schedule().startPeriod()),
            std::to_string(task.schedule().endPeriod()),
            std::to_string(task.schedule().startWeek()),
            std::to_string(task.schedule().endWeek()),
            task.classroom()};
}

}  // namespace

PostgresCustodian::PostgresCustodian(const DbConfig& config) : db_(config) {
    ensureSchema();
}

void PostgresCustodian::ensureSchema() {
    db_.execScript(kSchemaSql);
}

std::optional<Student> PostgresCustodian::findStudent(const std::string& id) {
    const auto rows = db_.query(
        "SELECT student_id, name, major, grade, class_name "
        "FROM students WHERE student_id = $1",
        {id});
    if (rows.empty()) {
        return std::nullopt;
    }
    return rowToStudent(rows.front());
}

std::vector<Student> PostgresCustodian::listStudents() {
    const auto rows =
        db_.query("SELECT student_id, name, major, grade, class_name "
                  "FROM students ORDER BY student_id");
    std::vector<Student> result;
    result.reserve(rows.size());
    for (const auto& row : rows) {
        result.push_back(rowToStudent(row));
    }
    return result;
}

void PostgresCustodian::saveStudent(const Student& student) {
    db_.execute(
        "INSERT INTO students(student_id, name, major, grade, class_name) "
        "VALUES($1, $2, $3, $4, $5) "
        "ON CONFLICT (student_id) DO UPDATE SET name = EXCLUDED.name, "
        "major = EXCLUDED.major, grade = EXCLUDED.grade, "
        "class_name = EXCLUDED.class_name",
        {student.id(), student.name(), student.major(),
         std::to_string(student.grade()), student.className()});
}

std::optional<Teacher> PostgresCustodian::findTeacher(const std::string& id) {
    const auto rows = db_.query(
        "SELECT teacher_id, name, title, department "
        "FROM teachers WHERE teacher_id = $1",
        {id});
    if (rows.empty()) {
        return std::nullopt;
    }
    return rowToTeacher(rows.front());
}

std::vector<Teacher> PostgresCustodian::listTeachers() {
    const auto rows =
        db_.query("SELECT teacher_id, name, title, department "
                  "FROM teachers ORDER BY teacher_id");
    std::vector<Teacher> result;
    result.reserve(rows.size());
    for (const auto& row : rows) {
        result.push_back(rowToTeacher(row));
    }
    return result;
}

void PostgresCustodian::saveTeacher(const Teacher& teacher) {
    db_.execute(
        "INSERT INTO teachers(teacher_id, name, title, department) "
        "VALUES($1, $2, $3, $4) "
        "ON CONFLICT (teacher_id) DO UPDATE SET name = EXCLUDED.name, "
        "title = EXCLUDED.title, department = EXCLUDED.department",
        {teacher.id(), teacher.name(), teacher.title(), teacher.department()});
}

std::optional<Secretary> PostgresCustodian::findSecretary(
    const std::string& id) {
    const auto rows = db_.query(
        "SELECT secretary_id, name, department "
        "FROM secretaries WHERE secretary_id = $1",
        {id});
    if (rows.empty()) {
        return std::nullopt;
    }
    return rowToSecretary(rows.front());
}

std::vector<Secretary> PostgresCustodian::listSecretaries() {
    const auto rows = db_.query(
        "SELECT secretary_id, name, department FROM secretaries "
        "ORDER BY secretary_id");
    std::vector<Secretary> result;
    result.reserve(rows.size());
    for (const auto& row : rows) {
        result.push_back(rowToSecretary(row));
    }
    return result;
}

void PostgresCustodian::saveSecretary(const Secretary& secretary) {
    db_.execute(
        "INSERT INTO secretaries(secretary_id, name, department) "
        "VALUES($1, $2, $3) "
        "ON CONFLICT (secretary_id) DO UPDATE SET name = EXCLUDED.name, "
        "department = EXCLUDED.department",
        {secretary.id(), secretary.name(), secretary.department()});
}

std::optional<Course> PostgresCustodian::findCourse(const std::string& code) {
    const auto rows = db_.query(
        "SELECT course_code, name, credits, hours, department, description "
        "FROM courses WHERE course_code = $1",
        {code});
    if (rows.empty()) {
        return std::nullopt;
    }
    return rowToCourse(rows.front());
}

std::vector<Course> PostgresCustodian::listCourses() {
    const auto rows = db_.query(
        "SELECT course_code, name, credits, hours, department, description "
        "FROM courses ORDER BY course_code");
    std::vector<Course> result;
    result.reserve(rows.size());
    for (const auto& row : rows) {
        result.push_back(rowToCourse(row));
    }
    return result;
}

void PostgresCustodian::saveCourse(const Course& course) {
    db_.execute(
        "INSERT INTO courses(course_code, name, credits, hours, department, "
        "description) VALUES($1, $2, $3, $4, $5, $6) "
        "ON CONFLICT (course_code) DO UPDATE SET name = EXCLUDED.name, "
        "credits = EXCLUDED.credits, hours = EXCLUDED.hours, "
        "department = EXCLUDED.department, description = EXCLUDED.description",
        {course.code(), course.name(), std::to_string(course.credits()),
         std::to_string(course.hours()), course.department(),
         course.description()});
}

std::optional<TeachingTask> PostgresCustodian::findTeachingTask(int id) {
    const auto rows = db_.query(
        "SELECT task_id, course_code, teacher_id, semester, capacity, weekday, "
        "start_period, end_period, start_week, end_week, classroom "
        "FROM teaching_tasks WHERE task_id = $1",
        {std::to_string(id)});
    if (rows.empty()) {
        return std::nullopt;
    }
    return rowToTeachingTask(rows.front());
}

std::vector<TeachingTask> PostgresCustodian::listTeachingTasks() {
    const auto rows = db_.query(
        "SELECT task_id, course_code, teacher_id, semester, capacity, weekday, "
        "start_period, end_period, start_week, end_week, classroom "
        "FROM teaching_tasks ORDER BY task_id");
    std::vector<TeachingTask> result;
    result.reserve(rows.size());
    for (const auto& row : rows) {
        result.push_back(rowToTeachingTask(row));
    }
    return result;
}

int PostgresCustodian::saveTeachingTask(TeachingTask& task) {
    if (task.id() == 0) {
        const auto rows = db_.query(
            "INSERT INTO teaching_tasks(course_code, teacher_id, semester, "
            "capacity, weekday, start_period, end_period, start_week, end_week, "
            "classroom) VALUES($1, $2, $3, $4, $5, $6, $7, $8, $9, $10) "
            "RETURNING task_id",
            taskParams(task));
        task.setId(integer(rows.front(), 0));
    } else {
        db_.execute(
            "UPDATE teaching_tasks SET course_code = $1, teacher_id = $2, "
            "semester = $3, capacity = $4, weekday = $5, start_period = $6, "
            "end_period = $7, start_week = $8, end_week = $9, classroom = $10 "
            "WHERE task_id = $11",
            [&]() {
                auto params = taskParams(task);
                params.push_back(std::to_string(task.id()));
                return params;
            }());
    }
    return task.id();
}

std::optional<Enrollment> PostgresCustodian::findEnrollment(int id) {
    const auto rows = db_.query(
        "SELECT enrollment_id, student_id, task_id, status, score, "
        "selected_at::text FROM enrollments WHERE enrollment_id = $1",
        {std::to_string(id)});
    if (rows.empty()) {
        return std::nullopt;
    }
    return rowToEnrollment(rows.front());
}

std::vector<Enrollment> PostgresCustodian::listEnrollments() {
    const auto rows = db_.query(
        "SELECT enrollment_id, student_id, task_id, status, score, "
        "selected_at::text FROM enrollments ORDER BY enrollment_id");
    std::vector<Enrollment> result;
    result.reserve(rows.size());
    for (const auto& row : rows) {
        result.push_back(rowToEnrollment(row));
    }
    return result;
}

std::vector<Enrollment> PostgresCustodian::listEnrollmentsByStudent(
    const std::string& studentId) {
    const auto rows = db_.query(
        "SELECT enrollment_id, student_id, task_id, status, score, "
        "selected_at::text FROM enrollments WHERE student_id = $1 "
        "ORDER BY enrollment_id",
        {studentId});
    std::vector<Enrollment> result;
    result.reserve(rows.size());
    for (const auto& row : rows) {
        result.push_back(rowToEnrollment(row));
    }
    return result;
}

std::vector<Enrollment> PostgresCustodian::listEnrollmentsByTask(int taskId) {
    const auto rows = db_.query(
        "SELECT enrollment_id, student_id, task_id, status, score, "
        "selected_at::text FROM enrollments WHERE task_id = $1 "
        "ORDER BY enrollment_id",
        {std::to_string(taskId)});
    std::vector<Enrollment> result;
    result.reserve(rows.size());
    for (const auto& row : rows) {
        result.push_back(rowToEnrollment(row));
    }
    return result;
}

void PostgresCustodian::saveEnrollment(Enrollment& enrollment) {
    if (enrollment.id() == 0) {
        const auto rows = db_.query(
            "INSERT INTO enrollments(student_id, task_id, status, score) "
            "VALUES($1, $2, $3, $4) RETURNING enrollment_id, "
            "selected_at::text",
            {enrollment.studentId(), std::to_string(enrollment.taskId()),
             enrollmentStatusToString(enrollment.status()),
             optionalNumber(enrollment.score())});
        enrollment.setId(integer(rows.front(), 0));
        enrollment.setSelectedAt(text(rows.front(), 1));
    } else {
        db_.execute(
            "UPDATE enrollments SET status = $1, score = $2 "
            "WHERE enrollment_id = $3",
            {enrollmentStatusToString(enrollment.status()),
             optionalNumber(enrollment.score()),
             std::to_string(enrollment.id())});
    }
}

}  // namespace css

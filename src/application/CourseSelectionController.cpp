#include "application/CourseSelectionController.h"

#include <algorithm>
#include <utility>

#include "domain/Exceptions.h"

namespace css {

CourseSelectionController::CourseSelectionController(ICustodian& custodian)
    : custodian_(custodian) {}

void CourseSelectionController::login(Role role, const std::string& id) {
    switch (role) {
        case Role::Student:
            if (!custodian_.findStudent(id).has_value()) {
                throw DomainException("学生编号不存在: " + id);
            }
            break;
        case Role::Teacher:
            if (!custodian_.findTeacher(id).has_value()) {
                throw DomainException("教师编号不存在: " + id);
            }
            break;
        case Role::Secretary:
            if (!custodian_.findSecretary(id).has_value()) {
                throw DomainException("教学秘书编号不存在: " + id);
            }
            break;
    }
    role_ = role;
    currentUserId_ = id;
}

void CourseSelectionController::logout() {
    role_.reset();
    currentUserId_.clear();
}

bool CourseSelectionController::loggedIn() const noexcept {
    return role_.has_value();
}

Role CourseSelectionController::currentRole() const {
    requireLogin();
    return *role_;
}

const std::string& CourseSelectionController::currentUserId() const noexcept {
    return currentUserId_;
}

std::string CourseSelectionController::currentUserName() {
    requireLogin();
    switch (*role_) {
        case Role::Student: {
            const auto student = custodian_.findStudent(currentUserId_);
            if (student.has_value()) {
                return student->name();
            }
            break;
        }
        case Role::Teacher: {
            const auto teacher = custodian_.findTeacher(currentUserId_);
            if (teacher.has_value()) {
                return teacher->name();
            }
            break;
        }
        case Role::Secretary: {
            const auto secretary = custodian_.findSecretary(currentUserId_);
            if (secretary.has_value()) {
                return secretary->name();
            }
            break;
        }
    }
    return currentUserId_;
}

void CourseSelectionController::requireLogin() const {
    if (!role_.has_value()) {
        throw DomainException("请先登录");
    }
}

void CourseSelectionController::requireRole(Role role) const {
    requireLogin();
    if (*role_ != role) {
        throw DomainException("当前角色无权执行该操作");
    }
}

std::string CourseSelectionController::lookupCourseName(
    const std::string& courseCode) {
    const auto course = custodian_.findCourse(courseCode);
    return course.has_value() ? course->name() : "未知课程";
}

std::string CourseSelectionController::lookupTeacherName(
    const std::string& teacherId) {
    const auto teacher = custodian_.findTeacher(teacherId);
    return teacher.has_value() ? teacher->name() : "未知教师";
}

TaskView CourseSelectionController::buildTaskView(const TeachingTask& task) {
    TaskView view{task, lookupCourseName(task.courseCode()),
                  lookupTeacherName(task.teacherId()),
                  countActiveEnrollments(task.id())};
    return view;
}

EnrollmentView CourseSelectionController::buildEnrollmentView(
    const Enrollment& enrollment, const std::string& studentName) {
    std::string courseName = "未知课程";
    std::string teacherName = "未知教师";
    std::string scheduleText;
    const auto task = custodian_.findTeachingTask(enrollment.taskId());
    if (task.has_value()) {
        courseName = lookupCourseName(task->courseCode());
        teacherName = lookupTeacherName(task->teacherId());
        scheduleText = task->schedule().toString();
    }
    return EnrollmentView{enrollment, courseName, teacherName, studentName,
                          scheduleText};
}

int CourseSelectionController::countActiveEnrollments(int taskId) {
    const auto enrollments = custodian_.listEnrollmentsByTask(taskId);
    int count = 0;
    for (const auto& enrollment : enrollments) {
        if (enrollment.isActive()) {
            ++count;
        }
    }
    return count;
}

std::vector<TaskView> CourseSelectionController::listAllTaskViews(
    const std::string& semester) {
    requireLogin();
    std::vector<TaskView> views;
    for (const auto& task : custodian_.listTeachingTasks()) {
        if (!semester.empty() && task.semester() != semester) {
            continue;
        }
        views.push_back(buildTaskView(task));
    }
    return views;
}

std::vector<TaskView> CourseSelectionController::listCurrentStudentTasks(
    const std::string& semester) {
    requireRole(Role::Student);
    return listAllTaskViews(semester);
}

void CourseSelectionController::checkStudentConflict(
    const std::string& studentId, const TeachingTask& task) {
    for (const auto& enrollment :
         custodian_.listEnrollmentsByStudent(studentId)) {
        if (!enrollment.isActive() ||
            enrollment.taskId() == task.id()) {
            continue;
        }
        const auto other = custodian_.findTeachingTask(enrollment.taskId());
        if (other.has_value() && task.conflictsWith(*other)) {
            throw DomainException(
                "与已选课程《" + lookupCourseName(other->courseCode()) +
                "》上课时间冲突");
        }
    }
}

Enrollment CourseSelectionController::enroll(int taskId) {
    requireRole(Role::Student);
    const auto task = custodian_.findTeachingTask(taskId);
    if (!task.has_value()) {
        throw DomainException("教学任务不存在");
    }
    if (!custodian_.findStudent(currentUserId_).has_value()) {
        throw DomainException("当前学生不存在");
    }
    for (const auto& enrollment :
         custodian_.listEnrollmentsByStudent(currentUserId_)) {
        if (enrollment.isActive() && enrollment.taskId() == taskId) {
            throw DomainException("已经选过该教学任务");
        }
    }
    if (!task->hasSeat(countActiveEnrollments(taskId))) {
        throw DomainException("教学任务容量已满");
    }
    checkStudentConflict(currentUserId_, *task);

    Enrollment enrollment(0, currentUserId_, taskId,
                          EnrollmentStatus::Selected, std::nullopt, "");
    custodian_.saveEnrollment(enrollment);
    return enrollment;
}

void CourseSelectionController::drop(int enrollmentId) {
    requireRole(Role::Student);
    const auto enrollment = custodian_.findEnrollment(enrollmentId);
    if (!enrollment.has_value()) {
        throw DomainException("选课记录不存在");
    }
    if (enrollment->studentId() != currentUserId_) {
        throw DomainException("不能退选其他学生的课程");
    }
    Enrollment updated = *enrollment;
    updated.drop();
    custodian_.saveEnrollment(updated);
}

std::vector<EnrollmentView> CourseSelectionController::listCurrentStudentEnrollments() {
    requireRole(Role::Student);
    std::vector<EnrollmentView> views;
    const std::string studentName = currentUserName();
    for (const auto& enrollment :
         custodian_.listEnrollmentsByStudent(currentUserId_)) {
        views.push_back(buildEnrollmentView(enrollment, studentName));
    }
    return views;
}

std::vector<EnrollmentView> CourseSelectionController::listCurrentStudentGrades() {
    requireRole(Role::Student);
    std::vector<EnrollmentView> views;
    const std::string studentName = currentUserName();
    for (const auto& enrollment :
         custodian_.listEnrollmentsByStudent(currentUserId_)) {
        if (!enrollment.score().has_value()) {
            continue;
        }
        views.push_back(buildEnrollmentView(enrollment, studentName));
    }
    return views;
}

std::vector<Course> CourseSelectionController::listCourses() {
    requireLogin();
    return custodian_.listCourses();
}

std::vector<Teacher> CourseSelectionController::listTeachers() {
    requireLogin();
    return custodian_.listTeachers();
}

std::vector<Student> CourseSelectionController::listStudents() {
    requireLogin();
    return custodian_.listStudents();
}

void CourseSelectionController::addCourse(const Course& course) {
    requireRole(Role::Secretary);
    if (custodian_.findCourse(course.code()).has_value()) {
        throw DomainException("课程代码已存在: " + course.code());
    }
    custodian_.saveCourse(course);
}

void CourseSelectionController::addTeacher(const Teacher& teacher) {
    requireRole(Role::Secretary);
    if (custodian_.findTeacher(teacher.id()).has_value()) {
        throw DomainException("教师编号已存在: " + teacher.id());
    }
    custodian_.saveTeacher(teacher);
}

void CourseSelectionController::addStudent(const Student& student) {
    requireRole(Role::Secretary);
    if (custodian_.findStudent(student.id()).has_value()) {
        throw DomainException("学生编号已存在: " + student.id());
    }
    custodian_.saveStudent(student);
}

void CourseSelectionController::checkTeacherConflict(
    const std::string& teacherId, const TeachingTask& task,
    int excludeTaskId) {
    for (const auto& other : custodian_.listTeachingTasks()) {
        if (other.id() == excludeTaskId) {
            continue;
        }
        if (other.teacherId() == teacherId && task.conflictsWith(other)) {
            throw DomainException("教师在该学期同一时间段已有教学任务");
        }
    }
}

void CourseSelectionController::checkClassroomConflict(
    const TeachingTask& task, int excludeTaskId) {
    for (const auto& other : custodian_.listTeachingTasks()) {
        if (other.id() == excludeTaskId) {
            continue;
        }
        if (other.classroom() == task.classroom() && task.conflictsWith(other)) {
            throw DomainException("教室在该学期同一时间段已被占用");
        }
    }
}

int CourseSelectionController::createTeachingTask(
    const std::string& courseCode, const std::string& teacherId,
    const std::string& semester, int capacity, const Schedule& schedule,
    const std::string& classroom) {
    requireLogin();
    if (*role_ != Role::Secretary && *role_ != Role::Teacher) {
        throw DomainException("当前角色无权安排教学任务");
    }

    std::string actualTeacherId = teacherId;
    if (*role_ == Role::Teacher) {
        if (!teacherId.empty() && teacherId != currentUserId_) {
            throw DomainException("教师只能为自己安排教学任务");
        }
        actualTeacherId = currentUserId_;
    }

    if (!custodian_.findCourse(courseCode).has_value()) {
        throw DomainException("课程代码不存在: " + courseCode);
    }
    if (!custodian_.findTeacher(actualTeacherId).has_value()) {
        throw DomainException("教师编号不存在: " + actualTeacherId);
    }

    TeachingTask task(0, courseCode, actualTeacherId, semester, capacity,
                      schedule, classroom);
    checkTeacherConflict(actualTeacherId, task, 0);
    checkClassroomConflict(task, 0);
    return custodian_.saveTeachingTask(task);
}

std::vector<TaskView> CourseSelectionController::listCurrentTeacherTasks() {
    requireRole(Role::Teacher);
    std::vector<TaskView> views;
    for (const auto& task : custodian_.listTeachingTasks()) {
        if (task.teacherId() == currentUserId_) {
            views.push_back(buildTaskView(task));
        }
    }
    return views;
}

std::vector<EnrollmentView> CourseSelectionController::listEnrollmentsForTask(
    int taskId) {
    requireLogin();
    const auto task = custodian_.findTeachingTask(taskId);
    if (!task.has_value()) {
        throw DomainException("教学任务不存在");
    }
    if (*role_ == Role::Teacher && task->teacherId() != currentUserId_) {
        throw DomainException("只能查看自己教学任务的选课名单");
    }
    if (*role_ == Role::Student) {
        throw DomainException("当前角色无权查看教学任务名单");
    }

    std::vector<EnrollmentView> views;
    for (const auto& enrollment :
         custodian_.listEnrollmentsByTask(taskId)) {
        if (!enrollment.isActive()) {
            continue;
        }
        const auto student = custodian_.findStudent(enrollment.studentId());
        views.push_back(buildEnrollmentView(
            enrollment, student.has_value() ? student->name() : "未知学生"));
    }
    return views;
}

void CourseSelectionController::grade(int enrollmentId, double score) {
    requireRole(Role::Teacher);
    const auto enrollment = custodian_.findEnrollment(enrollmentId);
    if (!enrollment.has_value()) {
        throw DomainException("选课记录不存在");
    }
    if (!enrollment->isActive()) {
        throw DomainException("已退课的记录不能评定成绩");
    }
    const auto task = custodian_.findTeachingTask(enrollment->taskId());
    if (!task.has_value()) {
        throw DomainException("教学任务不存在");
    }
    if (task->teacherId() != currentUserId_) {
        throw DomainException("只能评定自己教学任务的课程成绩");
    }
    Enrollment updated = *enrollment;
    updated.assignGrade(score);
    custodian_.saveEnrollment(updated);
}

}  // namespace css

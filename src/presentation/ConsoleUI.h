#pragma once

#include <iosfwd>
#include <optional>
#include <string>
#include <vector>

#include "application/CourseSelectionController.h"

namespace css {

/// 基于终端的表现层：负责菜单展示和用户输入，不直接访问数据层。
class ConsoleUI {
public:
    ConsoleUI(CourseSelectionController& controller, std::istream& input,
              std::ostream& output);

    int run();

private:
    void printMainMenu();
    bool login(Role role, const std::string& roleLabel);
    void studentLoop();
    void teacherLoop();
    void secretaryLoop();
    void createTaskFlow(bool needTeacherId);

    void printTasks(const std::vector<TaskView>& tasks);
    void printEnrollments(const std::vector<EnrollmentView>& enrollments);
    void printCourses(const std::vector<Course>& courses);
    void printTeachers(const std::vector<Teacher>& teachers);
    void printStudents(const std::vector<Student>& students);

    std::optional<std::string> readLine(const std::string& prompt);
    std::optional<std::string> readLineWithDefault(
        const std::string& prompt, const std::string& defaultValue);
    std::optional<int> readInt(const std::string& prompt);
    std::optional<double> readDouble(const std::string& prompt);

    CourseSelectionController& controller_;
    std::istream& in_;
    std::ostream& out_;
};

}  // namespace css

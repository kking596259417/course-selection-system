#include <exception>
#include <iostream>
#include <string>

#include "application/CourseSelectionController.h"
#include "application/DemoData.h"
#include "data/InMemoryCustodian.h"
#include "data/PostgresCustodian.h"
#include "presentation/ConsoleUI.h"

namespace {

void printUsage(const char* program) {
    std::cout << "用法: " << program << " [--memory] [--help]\n"
              << "  --memory  使用内存代管者并加载演示数据（离线体验）\n"
              << "  默认      连接 PostgreSQL 并启用代管者模式持久化\n"
              << "环境变量: COURSE_DB_HOST/COURSE_DB_PORT/COURSE_DB_NAME/"
                 "COURSE_DB_USER/COURSE_DB_PASSWORD 或 COURSE_DB_CONNINFO\n";
}

}  // namespace

int main(int argc, char** argv) {
    bool useMemory = false;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--memory") {
            useMemory = true;
        } else if (arg == "--help" || arg == "-h") {
            printUsage(argv[0]);
            return 0;
        } else {
            std::cerr << "未知参数: " << arg << "\n";
            printUsage(argv[0]);
            return 2;
        }
    }

    try {
        if (useMemory) {
            css::InMemoryCustodian custodian;
            css::seedDemoData(custodian);
            css::CourseSelectionController controller(custodian);
            css::ConsoleUI ui(controller, std::cin, std::cout);
            std::cout << "数据存储: 内存代管者（离线演示模式）\n";
            return ui.run();
        }

        const css::DbConfig config = css::DbConfig::fromEnvironment();
        css::PostgresCustodian custodian(config);
        css::CourseSelectionController controller(custodian);
        css::ConsoleUI ui(controller, std::cin, std::cout);
        std::cout << "数据存储: PostgreSQL（代管者模式）\n";
        return ui.run();
    } catch (const std::exception& error) {
        std::cerr << "启动失败: " << error.what() << "\n";
        return 1;
    }
}

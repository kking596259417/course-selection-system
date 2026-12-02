cmake_minimum_required(VERSION 3.16)

project(CourseSelectionSystem VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PostgreSQL REQUIRED)

# 核心库：领域层 + 应用逻辑层 + 数据管理层，供主程序和测试共同使用。
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/domain/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/application/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/data/*.cpp")

add_library(course_core STATIC ${CORE_SOURCES})
target_include_directories(course_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(course_core PUBLIC PostgreSQL::PostgreSQL)
target_compile_options(course_core PRIVATE -Wall -Wextra -Wpedantic)

# 表现层 + 程序入口。
file(GLOB APP_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/presentation/*.cpp")

add_executable(course-selection ${APP_SOURCES})
target_link_libraries(course-selection PRIVATE course_core)
target_compile_options(course-selection PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)
if(BUILD_TESTING)
    file(GLOB TEST_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp")
    if(TEST_SOURCES)
        add_executable(course-selection-tests ${TEST_SOURCES})
        target_link_libraries(course-selection-tests PRIVATE course_core)
        target_compile_options(course-selection-tests PRIVATE
            -Wall -Wextra -Wpedantic)
        add_test(NAME course-selection-tests COMMAND course-selection-tests)
    endif()
endif()

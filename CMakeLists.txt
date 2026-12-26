cmake_minimum_required(VERSION 3.14)
project(UniversityManagementSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ums STATIC src/input.cpp src/gradebook.cpp src/portal.cpp src/cafe.cpp src/games.cpp)
target_include_directories(ums PUBLIC src)

add_executable(university src/main.cpp)
target_link_libraries(university PRIVATE ums)

enable_testing()
add_executable(ums_tests tests/tests.cpp)
target_link_libraries(ums_tests PRIVATE ums)
add_test(NAME ums_tests COMMAND ums_tests ${CMAKE_SOURCE_DIR}/data)

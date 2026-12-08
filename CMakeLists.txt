cmake_minimum_required(VERSION 3.21)
project(ChineseChess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_executable(chess src/main.cpp src/ui/MainWindow.cpp)
target_link_libraries(chess PRIVATE Qt6::Widgets)

add_library(chess_core STATIC
    src/core/Types.cpp)
target_include_directories(chess_core PUBLIC src)

enable_testing()
add_executable(test_types tests/core/test_types.cpp)
target_link_libraries(test_types PRIVATE chess_core)
add_test(NAME core_types COMMAND test_types)
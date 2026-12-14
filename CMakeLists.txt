cmake_minimum_required(VERSION 3.21)
project(ChineseChess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_executable(chess src/main.cpp src/ui/MainWindow.cpp)
target_link_libraries(chess PRIVATE Qt6::Widgets)

add_library(chess_core STATIC
    src/core/Types.cpp
    src/core/Rules.cpp
    src/core/Piece.cpp)
target_include_directories(chess_core PUBLIC src)

enable_testing()
add_executable(test_types tests/core/test_types.cpp)
target_link_libraries(test_types PRIVATE chess_core)
add_test(NAME core_types COMMAND test_types)

add_executable(test_rules tests/core/test_rules.cpp)
target_link_libraries(test_rules PRIVATE chess_core)
add_test(NAME core_rules COMMAND test_rules)

add_executable(test_piece tests/core/test_piece.cpp)
target_link_libraries(test_piece PRIVATE chess_core)
add_test(NAME core_piece COMMAND test_piece)
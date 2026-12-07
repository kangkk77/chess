cmake_minimum_required(VERSION 3.21)
project(ChineseChess LANGUAGES CXX)

set(CMAKE_CXX_STANDAND 17)
set(CMAKE_CXX_STANDAED_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_executable(chess src/main.cpp src/ui/mainwindow.cpp)
target_link_libraries(chess PRIVATE Qt6::Widgets)
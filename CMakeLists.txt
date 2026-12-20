cmake_minimum_required(VERSION 3.21)
project(ChineseChess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)
set(CMAKE_AUTOMOC ON)
add_executable(chess
    src/main.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    src/ui/BoardWidget.h
    src/ui/BoardWidget.cpp
    src/ui/NewGameDialog.h
    src/ui/NewGameDialog.cpp
    src/ui/StatsDialog.h
    src/ui/StatsDialog.cpp)
target_link_libraries(chess PRIVATE chess_app Qt6::Widgets)

add_library(chess_core STATIC
    src/core/Types.cpp
    src/core/Rules.cpp
    src/core/Board.cpp
    src/core/Piece.cpp
    src/core/General.cpp
    src/core/Advisor.cpp
    src/core/Elephant.cpp
    src/core/Horse.cpp
    src/core/Chariot.cpp
    src/core/Cannon.cpp
    src/core/Soldier.cpp
    src/core/PieceFactory.cpp
    src/core/ChessGame.cpp)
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

add_executable(test_piece_factory tests/core/test_piece_factory.cpp)
target_link_libraries(test_piece_factory PRIVATE chess_core)
add_test(NAME core_piece_factory COMMAND test_piece_factory)

add_executable(test_board tests/core/test_board.cpp)
target_link_libraries(test_board PRIVATE chess_core)
add_test(NAME core_board COMMAND test_board)

add_executable(test_moves tests/core/test_moves.cpp)
target_link_libraries(test_moves PRIVATE chess_core)
add_test(NAME core_moves COMMAND test_moves)

add_executable(test_check tests/core/test_check.cpp)
target_link_libraries(test_check PRIVATE chess_core)
add_test(NAME core_check COMMAND test_check)

add_executable(test_game tests/core/test_game.cpp)
target_link_libraries(test_game PRIVATE chess_core)
add_test(NAME core_game COMMAND test_game)

add_executable(test_game_status tests/core/test_game_status.cpp)
target_link_libraries(test_game_status PRIVATE chess_core)
add_test(NAME core_game_status COMMAND test_game_status)

add_library(chess_ai STATIC
    src/ai/RandomStrategy.cpp
    src/ai/GreedyStrategy.cpp
    src/ai/AIFactory.cpp)
target_link_libraries(chess_ai PUBLIC chess_core)

add_executable(test_ai tests/core/test_ai.cpp)
target_link_libraries(test_ai PRIVATE chess_ai)
add_test(NAME ai COMMAND test_ai)

add_library(chess_record STATIC
    src/record/Iccs.cpp
    src/record/GameRecord.cpp)
target_link_libraries(chess_record PUBLIC chess_core Qt6::Core)

add_executable(test_record tests/core/test_record.cpp)
target_link_libraries(test_record PRIVATE chess_record)
add_test(NAME record COMMAND test_record)

add_library(chess_app STATIC
    src/app/Player.h
    src/app/Player.cpp
    src/app/LocalPlayer.h
    src/app/LocalPlayer.cpp
    src/app/AIPlayer.h
    src/app/AIPlayer.cpp
    src/app/GameConfig.h
    src/app/GameConfig.cpp
    src/app/StatsRepository.h
    src/app/StatsRepository.cpp
    src/app/GameController.h
    src/app/GameController.cpp)
target_link_libraries(chess_app PUBLIC chess_core chess_ai chess_record Qt6::Core)

add_executable(test_stats tests/app/test_stats.cpp)
target_link_libraries(test_stats PRIVATE chess_app)
add_test(NAME app_stats COMMAND test_stats)

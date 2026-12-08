// 负责人：成员 A（基础类型：阵营、棋子种类、坐标、走法）
#pragma once

#include <iosfwd>

// 棋盘
constexpr int BOARD_ROWS = 10;
constexpr int BOARD_COLS = 9;

// 阵营
enum class Side { Red, Black };

// 换边：红变黑、黑变红。
Side opposite(Side side);

// 棋子种类：帅(将) 仕(士) 相(象) 马 车 炮 兵(卒)
enum class PieceType { General, Advisor, Elephant, Horse, Chariot, Cannon, Soldier };

// 位移
struct Offset {
    int dRow = 0;
    int dCol = 0;
};

// 棋盘上的一个格子
struct Position {
    int row = -1;
    int col = -1;

    bool isValid() const; // 是否在棋盘内
    bool operator==(const Position& other) const;
    bool operator!=(const Position& other) const;
};

// 格子加位移得到新格子：from + Offset{-1, 0}
Position operator+(const Position& pos, const Offset& offset);

// 一步棋：从 from 走到 to。
struct Move {
    Position from;
    Position to;

    Move() = default;
    Move(Position from, Position to);

    bool operator==(const Move& other) const;
    bool operator!=(const Move& other) const;
};

// 按 ICCS 坐标输出一步棋，例如炮二平五输出 h2e2。测试失败时方便看。
std::ostream& operator<<(std::ostream& os, const Move& move);

// 对局状态
enum class GameStatus { Playing, RedWin, BlackWin, Draw };

// 结束原因：将死、困毙、认输、步数用尽（选做 4“60 回合无吃子判和”才用到）
enum class EndReason { None, Checkmate, Stalemate, Resign, MoveLimit };

// 负责人：成员 A（基础类型：阵营、棋子种类、坐标、走法）
#pragma once

#include <iosfwd>

//棋盘坐标约定（全项目统一，界面、AI、棋谱都按这个来）：
//   行 row：0~9。第 0 行是黑方底线，第 9 行是红方底线；
//           河界在第 4 行和第 5 行之间，0~4 行是黑方一侧，5~9 行是红方一侧。
//   列 col：0~8，从红方看从左到右。
//   红方“向前”是 row 减小，黑方“向前”是 row 增大。红方先走。
//   和 ICCS 坐标的对应：列 a~i 就是 col 0~8，ICCS 行号 = 9 - row。
constexpr int BOARD_ROWS = 10;
constexpr int BOARD_COLS = 9;

// 阵营
enum class Side { Red, Black };

// 换边：红变黑、黑变红。
Side opposite(Side side);

// 棋子种类：帅(将) 仕(士) 相(象) 马 车 炮 兵(卒)
enum class PieceType { General, Advisor, Elephant, Horse, Chariot, Cannon, Soldier };

// 位移：行、列各变化多少，走法生成里用来算落点。
struct Offset {
    int dRow = 0;  // 行偏移，负数表示向黑方底线方向（红方“向前”）
    int dCol = 0;  // 列偏移，负数向左、正数向右
};

// 棋盘上的一个格子
struct Position {
    int row = -1;  // 行号 0~9，默认 -1 表示无效位置
    int col = -1;  // 列号 0~8，默认 -1 表示无效位置

    bool isValid() const; // 是否在棋盘内
    bool operator==(const Position& other) const; // 两个格子的行、列都相同
    bool operator!=(const Position& other) const; // 与 == 相反
};

// 格子加位移得到新格子：from + Offset{-1, 0}
Position operator+(const Position& pos, const Offset& offset);

// 一步棋：从 from 走到 to。
struct Move {
    Position from;
    Position to;

    Move() = default;
    // 用起点和终点构造一步棋。
    Move(Position from, Position to);

    // 起点和终点都相同才算同一步棋。
    bool operator==(const Move& other) const;
    // 与 == 相反。
    bool operator!=(const Move& other) const;
};

// 按 ICCS 坐标输出一步棋，例如炮二平五输出 h2e2。测试失败时方便看。
std::ostream& operator<<(std::ostream& os, const Move& move);

// 对局状态：进行中、红方胜、黑方胜（本项目不判和，所以没有和棋状态）。
enum class GameStatus { Playing, RedWin, BlackWin };

// 结束原因：None 表示对局仍在进行；Checkmate 表示被将死；
// Stalemate 表示困毙（没被将军但没有任何合法走法）；Resign 表示有一方认输。
enum class EndReason { None, Checkmate, Stalemate, Resign};

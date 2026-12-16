// 负责人：成员 A（棋盘：格子、棋子管理、将军判断和 FEN 转换）
#pragma once
#include <array>
#include <memory>
#include <string>
#include "Piece.h"
#include "Types.h"

// 棋盘：保存 10 行 9 列的格子，每个格子用 unique_ptr 管理一个棋子。
// 负责放子、取子、走子、判断某个格子是否被攻击、判断是否被将军，以及棋盘 FEN 的读写。
class Board {
public:
    Board();                                    // 空棋盘
    // 返回摆好标准开局的棋盘。
    static Board standard();                    // 标准开局
    // 拷贝构造：对每个棋子调用 clone() 做深拷贝，两个棋盘互不影响。
    Board(const Board& other);                  // 深拷贝：逐个调用 clone()
    // 拷贝赋值：先判断自赋值，再深拷贝 other 的每个棋子。
    Board& operator=(const Board& other);
    // 移动构造：把 other 的棋子指针全部移过来，other 变成空棋盘；noexcept 便于容器使用。
    Board(Board&& other) noexcept;
    // 移动赋值：先判断自赋值，再转移 other 的棋子，other 变成空棋盘。
    Board& operator=(Board&& other) noexcept;
    // 析构函数：unique_ptr 自动释放所有棋子，不需要手动 delete。
    ~Board();
    // 返回 pos 上的棋子；pos 越界或该格为空时返回 nullptr。
    const Piece* pieceAt(Position pos) const;
    // 判断 pos 是否为空格；pos 越界时返回 false。
    bool isEmpty(Position pos) const;
    // 在 pos 放下一个棋子（所有权转给棋盘）；pos 越界时抛 std::out_of_range。
    // 如果该格原来已有棋子，原来的棋子会被释放替换。
    void placePiece(Position pos, std::unique_ptr<Piece> piece);
    // 把 pos 上的棋子拿走并返回所有权；pos 越界时抛 std::out_of_range，空格返回 nullptr。
    std::unique_ptr<Piece> takePiece(Position pos);
    // 按 move 走子：把起点棋子放到终点，返回被吃掉的棋子（没吃子返回 nullptr）。
    // 起点没有棋子时抛 std::invalid_argument，坐标越界时抛 std::out_of_range。
    std::unique_ptr<Piece> movePiece(const Move& move);
    // 找到 side 一方的帅/将位置；找不到时返回默认的无效 Position{-1,-1}。
    Position findGeneral (Side side) const;
    // 判断 pos 是否被 attacker 一方的任意棋子攻击（只按棋子走法判断，不含将帅照面）。
    bool isAttackedBy (Position pos,Side attacker) const;
    // 判断 side 一方是否被将军：既检查棋子攻击，也检查将帅同列相对且中间无子。
    // 找不到 side 的帅/将时返回 false。
    bool isInCheck(Side side) const;
    // 输出棋盘摆放部分的 FEN（10 行用 / 分隔），不包含轮到谁走的标记。
    std::string toFen() const;
    // 从棋盘摆放部分的 FEN 还原棋盘：大写红方、小写黑方，连续空格用数字表示。
    // 格式错误（行数/列数不对、非法字符、棋子越界等）时抛 std::invalid_argument。
    static Board fromFen(const std::string& fen);

private:
    // 把 other 的每个棋子 clone() 后放进当前棋盘（深拷贝）。
    void copyFrom(const Board& other);
    // 把 other 的每个棋子用 std::move 转移过来，other 的格子变成空。
    void moveFrom(Board& other);
    // 格子数组：cells_[row][col]，row 0 是黑方底线、9 是红方底线，col 0~8 从红方看从左到右。
    std::array<std::array<std::unique_ptr<Piece>, BOARD_COLS>, BOARD_ROWS> cells_;
};
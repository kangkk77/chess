// 负责人：成员 A（棋子基类与存活计数）
#pragma once
#include<memory>
#include<string>
#include<vector>
#include "Types.h"


class Board;

// 棋子抽象基类：统一保存阵营，并规定所有棋子都要提供的接口。
// 具体走法由 General、Advisor、Elephant、Horse、Chariot、Cannon、Soldier 派生类实现。
class Piece {
public:
    // 创建一个属于 side 的棋子，并把全局存活棋子数加一。
    explicit Piece(Side side);
    // 析构时把全局存活棋子数减一（测试用它检查内存泄漏）。
    virtual ~Piece();
    // 拷贝构造：复制阵营并让存活计数加一，clone() 依赖它。
    Piece(const Piece& other);
    // 禁止赋值：避免通过基类引用赋值造成对象切片或计数混乱。
    Piece& operator=(const Piece& other) = delete;
    // 返回棋子所属阵营。
    Side side() const;

    // 返回棋子种类，由派生类实现。
    virtual PieceType type() const = 0;
    // 返回中文名称（红黑方不同，如“帅”和“将”），由派生类实现。
    virtual std::string name() const = 0;
    // 返回棋子价值（AI 吃子时比较用），由派生类实现。
    virtual int value() const = 0;
    // 按本棋子的走法规则生成候选落点。
    // 只考虑走法本身，不检查走后自己是否被将军，送将和将帅照面由 ChessGame 统一过滤。
    virtual std::vector<Position> candidateMoves(const Board& board, Position from) const = 0;
    // 深拷贝一个同类同阵营的棋子，棋盘深拷贝时调用。
    virtual std::unique_ptr<Piece> clone() const = 0;
    // 返回当前存活的棋子对象总数，测试用它检查是否有棋子泄漏。
    static int liveCount();
protected:
    // 判断棋子能不能落到格子 to 上：to 要在棋盘内，且是空格或对方的棋子。
    bool canLandOn(const Board& board, Position to) const;
private:
    // 所属阵营：红方或黑方。
    Side side_;
    // 所有存活棋子共用的计数器，在 Piece.cpp 中定义。
    static int liveCount_; 
};
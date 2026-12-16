// 负责人：成员 A（棋子：帅/将）
#pragma once
#include<memory>
#include<string>
#include<vector>

#include "Piece.h"

// 帅/将：红方叫“帅”、黑方叫“将”，只能在九宫内横或竖走一格。
class General : public Piece {
public:
    // 创建属于 side 的帅/将。
    explicit General(Side side);
    // 返回棋子种类 General。
    PieceType type() const override;
    // 返回中文名称：红方“帅”，黑方“将”。
    std::string name() const override;
    // 返回棋子价值 10000，是价值最高的棋子。
    int value() const override;
    // 生成九宫内上下左右一格且可落子的候选落点。
    // 这里不检查将帅照面和送将，由 ChessGame 和 Board::isInCheck() 统一判断。
    std::vector<Position> candidateMoves(const Board& board, Position from) const override;
    // 深拷贝一个帅/将，返回新的对象。
    std::unique_ptr<Piece> clone() const override;
};
// 负责人：成员 A（棋子：仕/士）
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "Piece.h"

// 仕/士：红方叫“仕”、黑方叫“士”，只能在九宫内斜走一格。
class Advisor : public Piece {
public:
    // 创建属于 side 的仕/士。
    explicit Advisor(Side side);
    // 返回棋子种类 Advisor。
    PieceType type() const override;
    // 返回中文名称：红方“仕”，黑方“士”。
    std::string name() const override;
    // 返回棋子价值 200。
    int value() const override;
    // 生成九宫内四个斜向一格且可落子的候选落点。
    // 不检查走后自己是否被将军，送将和将帅照面由 ChessGame 统一过滤。
    std::vector<Position> candidateMoves(const Board& board,Position from) const
override;
    // 深拷贝一个仕/士，返回新的对象。
    std::unique_ptr<Piece> clone() const override;
};

// 负责人：成员 A（棋子：兵/卒）
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "Piece.h"

// 兵/卒：红方叫“兵”、黑方叫“卒”，只能向前走一格，过河后还能左右走一格，不能后退。
class Soldier : public Piece {
public:
    // 创建属于 side 的兵/卒。
    explicit Soldier(Side side);

    // 返回棋子种类 Soldier。
    PieceType type() const override;
    // 返回中文名称：红方“兵”，黑方“卒”。
    std::string name() const override;
    // 返回棋子价值 100。
    int value() const override;
    // 生成向前一格以及（已过河时）左右一格的候选落点。
    // 不检查走后自己是否被将军，送将和将帅照面由 ChessGame 统一过滤。
    std::vector<Position> candidateMoves(const Board& board, Position from) const override;
    // 深拷贝一个兵/卒，返回新的对象。
    std::unique_ptr<Piece> clone() const override;
};
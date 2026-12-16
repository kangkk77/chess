// 负责人：成员 A（棋子：炮）
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "Piece.h"

// 炮：不吃子时和车一样沿直线走；吃子时中间必须正好隔一个棋子（炮架）。
class Cannon : public Piece {
public:
    // 创建属于 side 的炮。
    explicit Cannon(Side side);

    // 返回棋子种类 Cannon。
    PieceType type() const override;
    // 返回中文名称“炮”，红黑方相同。
    std::string name() const override;
    // 返回棋子价值 400。
    int value() const override;
    // 生成四个直线方向上的候选落点：炮架前可走空格，炮架后只能吃第一个棋子。
    // 不检查走后自己是否被将军，送将和将帅照面由 ChessGame 统一过滤。
    std::vector<Position> candidateMoves(const Board& board, Position from) const override;
    // 深拷贝一门炮，返回新的对象。
    std::unique_ptr<Piece> clone() const override;
};
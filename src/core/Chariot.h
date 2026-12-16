// 负责人：成员 A（棋子：车）
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "Piece.h"

// 车：横竖直线走任意格，不能越过棋子，可以吃掉遇到的第一个对方棋子。
class Chariot : public Piece {
public:
    // 创建属于 side 的车。
    explicit Chariot (Side side);

    // 返回棋子种类 Chariot。
    PieceType type() const override;
    // 返回中文名称“车”，红黑方相同。
    std::string name() const override;
    // 返回棋子价值 900。
    int value() const override;
    // 生成四个直线方向上遇到第一个棋子前的所有候选落点。
    // 不检查走后自己是否被将军，送将和将帅照面由 ChessGame 统一过滤。
    std::vector<Position> candidateMoves(const Board& board, Position from) const override;
    // 深拷贝一辆车，返回新的对象。
    std::unique_ptr<Piece> clone() const override;
};
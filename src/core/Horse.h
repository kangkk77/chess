// 负责人：成员 A（棋子：马）
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "Piece.h"

// 马：走日字，朝走的方向紧挨着的马腿有子时不能走（蹩马腿）。
class Horse : public Piece {
public:
    // 创建属于 side 的马。
    explicit Horse(Side side);

    // 返回棋子种类 Horse。
    PieceType type() const override;
    // 返回中文名称“马”，红黑方相同。
    std::string name() const override;
    // 返回棋子价值 400。
    int value() const override;
    // 生成八个日字方向中落点合法且马腿没被蹩的候选落点。
    // 不检查走后自己是否被将军，送将和将帅照面由 ChessGame 统一过滤。
    std::vector<Position> candidateMoves(const Board& board, Position from) const override;
    // 深拷贝一匹马，返回新的对象。
    std::unique_ptr<Piece> clone() const override;
};
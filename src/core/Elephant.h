// 负责人：成员 A（棋子：相/象）
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "Piece.h"

// 相/象：红方叫“相”、黑方叫“象”，斜走两格（田字），不能过河，象眼被堵不能走。
class Elephant : public Piece {
public:
    // 创建属于 side 的相/象。
    explicit Elephant(Side side);

    // 返回棋子种类 Elephant。
    PieceType type() const override;
    // 返回中文名称：红方“相”，黑方“象”。
    std::string name() const override;
    // 返回棋子价值 200。
    int value() const override;
    // 生成四个田字方向中不出界、不过河、不塞象眼且可落子的候选落点。
    // 不检查走后自己是否被将军，送将和将帅照面由 ChessGame 统一过滤。
    std::vector<Position> candidateMoves(const Board& board, Position from) const override;
    // 深拷贝一个相/象，返回新的对象。
    std::unique_ptr<Piece> clone() const override;
};
// 负责人：成员 A（棋子：兵/卒）
#include "Soldier.h"
#include <vector>
#include "Rules.h"

// 基类 Piece 保存阵营并维护存活计数，这里只需要把阵营传给基类。
Soldier::Soldier(Side side) : Piece(side) {}

PieceType Soldier::type() const {
    return PieceType::Soldier;
}

std::string Soldier::name() const {
    return side() == Side::Red ? "兵" : "卒";
}

int Soldier::value() const {
    return 100;
}

// 规则：兵/卒只能向前走一格，过河后还能左右走一格，不能后退。
std::vector<Position> Soldier::candidateMoves(const Board& board, Position from) const {
    std::vector<Position> moves;
    // 红方“向前”是行号减小，黑方“向前”是行号增大。
    int forward = (side() == Side::Red) ? -1 : 1;
    Position to = from + Offset{forward, 0};
    if (canLandOn(board, to)) {
        moves.emplace_back(to);
    }
    // 看起点是否已过河，过河后才能左右走
    if (rules::hasCrossedRiver(from, side())) {
        Position left = from + Offset{0, -1};
        if (canLandOn(board, left)) {
            moves.emplace_back(left);
        }
        Position right = from + Offset{0, 1};
        if (canLandOn(board, right)) {
            moves.emplace_back(right);
        }
    }
    return moves;
}

// 用拷贝构造创建同阵营的新对象；Piece 的拷贝构造会让存活计数加一。
std::unique_ptr<Piece> Soldier::clone() const {
    return std::make_unique<Soldier>(*this);
}
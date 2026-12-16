// 负责人：成员 A（棋子：仕/士）
#include "Advisor.h"
#include <vector>
#include "Rules.h"

// 基类 Piece 保存阵营并维护存活计数，这里只需要把阵营传给基类。
Advisor::Advisor(Side side) : Piece(side) {}

PieceType Advisor::type() const {
    return PieceType::Advisor;
}

std::string Advisor::name() const {
    return side() == Side::Red?"仕":"士";
}

int Advisor::value() const {
    return 200;
}

// 规则：仕/士只能在九宫内斜走一格。
std::vector<Position> Advisor::candidateMoves(const Board& board, Position from) const {
    std::vector<Position> moves;
    const Offset steps[4] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    for (const Offset& step : steps) {
        Position to = from + step;
        // 落点必须在九宫内，且不能是自己的棋子
        if (rules::inPalace(to, side()) && canLandOn(board, to)) {
            moves.emplace_back(to);
        }
    }
    return moves;
}

// 用拷贝构造创建同阵营的新对象；Piece 的拷贝构造会让存活计数加一。
std::unique_ptr<Piece> Advisor::clone() const {
    return std::make_unique<Advisor>(*this);
}
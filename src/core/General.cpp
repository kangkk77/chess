#include "General.h"
#include <vector>
#include "Rules.h"

General::General(Side side) : Piece(side) {}

PieceType General::type() const {
    return PieceType::General;
}

std::string General::name() const {
    return side() == Side::Red ? "帅" : "将";
}

int General::value() const {
    return 10000;
}

// 规则：帅/将只能在九宫内横或竖走一格。
std::vector<Position> General::candidateMoves(const Board& board, Position from) const {
    std::vector<Position> moves;
    const Offset steps[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (const Offset& step : steps) {
        Position to = from + step;
        // 落点必须在九宫内，且不能是自己的棋子
        if (rules::inPalace(to, side()) && canLandOn(board, to)) {
            moves.emplace_back(to);
        }
    }
    return moves;
}

std::unique_ptr<Piece> General::clone() const {
    return std::make_unique<General> (*this);
}
#include "General.h"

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

std::vector<Position> General::candidateMoves(const Board& board,Position from)
const {
    return std::vector<Position>();
}

std::unique_ptr<Piece> General::clone() const {
    return std::make_unique<General> (*this);
}
#include "Advisor.h"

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

std::vector<Position> Advisor::candidateMoves(const Board& board,Position from)
const {
    return std::vector<Position>();
}

std::unique_ptr<Piece> Advisor::clone() const {
    return std::make_unique<Advisor>(*this);
}
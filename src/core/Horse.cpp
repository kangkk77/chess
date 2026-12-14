#include "Horse.h"

Horse::Horse(Side side) : Piece(side) {}

PieceType Horse::type() const {
    return PieceType::Horse;
}

std::string Horse::name() const {
    return "马";
}

int Horse::value() const {
    return 400;
}

std::vector<Position> Horse::candidateMoves(const Board& board, Position from) const {
    return std::vector<Position>();
}

std::unique_ptr<Piece> Horse::clone() const {
    return std::make_unique<Horse>(*this);
}
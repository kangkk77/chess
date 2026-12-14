#include "Elephant.h"

Elephant::Elephant(Side side) : Piece(side) {}

PieceType Elephant::type() const {
    return PieceType::Elephant;
}

std::string Elephant::name() const {
    return side() == Side::Red ? "相" : "象";
}

int Elephant::value() const {
    return 200;
}

std::vector<Position> Elephant::candidateMoves(const Board& board, Position from) const {
    return std::vector<Position>();
}

std::unique_ptr<Piece> Elephant::clone() const {
    return std::make_unique<Elephant>(*this);
}
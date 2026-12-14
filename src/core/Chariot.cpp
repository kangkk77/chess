#include "Chariot.h"

Chariot::Chariot(Side side) : Piece(side) {}

PieceType Chariot::type() const {
    return PieceType::Chariot;
}

std::string Chariot::name() const {
    return "车";
}

int Chariot::value() const {
    return 900;
}

std::vector<Position> Chariot::candidateMoves(const Board& board, Position from) const {
    return std::vector<Position>();
}

std::unique_ptr<Piece> Chariot::clone() const {
    return std::make_unique<Chariot>(*this);
}
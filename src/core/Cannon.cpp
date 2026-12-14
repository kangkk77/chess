#include "Cannon.h"

Cannon::Cannon(Side side) : Piece(side) {}

PieceType Cannon::type() const {
    return PieceType::Cannon;
}

std::string Cannon::name() const {
    return "炮";
}

int Cannon::value() const {
    return 400;
}

std::vector<Position> Cannon::candidateMoves(const Board& board, Position from) const {
    return std::vector<Position>();
}

std::unique_ptr<Piece> Cannon::clone() const {
    return std::make_unique<Cannon>(*this);
}
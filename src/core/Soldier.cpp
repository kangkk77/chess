#include "Soldier.h"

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

std::vector<Position> Soldier::candidateMoves(const Board& board, Position from) const {
    return std::vector<Position>();
}

std::unique_ptr<Piece> Soldier::clone() const {
    return std::make_unique<Soldier>(*this);
}
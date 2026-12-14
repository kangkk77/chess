#pragma once
#include <memory>
#include <string>
#include <vector>

#include "Piece.h"

class Chariot : public Piece {
public:
    explicit Chariot (Side side);

    PieceType type() const override;
    std::string name() const override;
    int value() const override;
    std::vector<Position> candidateMoves(const Board& board, Position from) const override;
    std::unique_ptr<Piece> clone() const override;
};
#pragma once
#include <memory>

#include "Piece.h"
#include "Types.h"

class PieceFactory {
public:
    static std::unique_ptr<Piece> create(PieceType type,Side side);
    static std::unique_ptr<Piece> fromFenChar(char c);
    static char toFenChar(const Piece& piece);
};
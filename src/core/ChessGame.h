#pragma once

#include <optional>
#include <string>
#include <vector>
#include "Board.h"
#include "Types.h"

struct MoveRecord {
    Move move;
    PieceType moved;
    std::optional<PieceType> captured;
    std::string notation;
    bool givesCheck = false;
};

class ChessGame {
public:
    ChessGame();
    ChessGame(const Board& board,Side sideToMove);
    const Board& board() const;
    Side sideToMove() const;
    const std::vector<MoveRecord>& history() const;
    std::vector<Move> legalMoves() const;
    std::vector<Move> legalMovesFrom(Position from) const;
    bool isLegal(const Move& move) const;
    bool makeMove(const Move& move);
    bool undoMove();
    bool isInCheck() const;
private:
    bool wouldBeInCheck(const Move& move) const;

    Board board_;
    Side sideToMove_;
    std::vector<MoveRecord> history_;
};
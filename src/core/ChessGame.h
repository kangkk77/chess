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
    bool givesCheck = false;
};

class ChessGame {
public:
    ChessGame();
    ChessGame(const Board& board,Side sideToMove);
    static ChessGame fromFen(const std::string& fen);
    const Board& board() const;
    Side sideToMove() const;
    const std::vector<MoveRecord>& history() const;
    std::vector<Move> legalMoves() const;
    std::vector<Move> legalMovesFrom(Position from) const;
    bool isLegal(const Move& move) const;
    bool makeMove(const Move& move);
    bool undoMove();
    bool isInCheck() const;
    GameStatus status() const;
    EndReason endReason() const;
    void resign(Side side);
    std::string toFen() const;
private:
    bool wouldBeInCheck(const Move& move) const;
    bool hasLegalMove() const;
    void updateStatus();
    Board board_;
    Side sideToMove_;
    std::vector<MoveRecord> history_;
    GameStatus status_;
    EndReason endReason_;
};
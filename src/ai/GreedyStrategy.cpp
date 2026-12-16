#include "GreedyStrategy.h"
#include "core/Board.h"
#include "core/ChessGame.h"
#include "core/Piece.h"

GreedyStrategy::GreedyStrategy() {
}

GreedyStrategy::GreedyStrategy(unsigned int seed) : fallback_(seed) {
}

std::string GreedyStrategy::name() const {
    return "普通";
}

std::optional<Move> GreedyStrategy::chooseMove(const ChessGame& game) {
    if (game.status() != GameStatus::Playing) {
        return std::nullopt;
    }
    // 在所有合法走法里找“目标格上有对方棋子、且这个子最值钱”的一步。
    std::optional<Move> best;
    int bestValue = 0;
    for (const Move& move : game.legalMoves()) {
        const Piece* target = game.board().pieceAt(move.to);
        if (target != nullptr && target->value() > bestValue) {
            best = move;
            bestValue = target->value();
        }
    }

    if (best.has_value()) {
        return best;
    }
    return fallback_.chooseMove(game);
}
#include "RandomStrategy.h"
#include <vector>
#include "core/ChessGame.h"

RandomStrategy::RandomStrategy() {
    std::random_device device;
    rng_.seed(device());
}

RandomStrategy::RandomStrategy(unsigned int seed) {
    rng_.seed(seed);
}

std::string RandomStrategy::name() const {
    return "简单";
}

std::optional<Move> RandomStrategy::chooseMove(const ChessGame& game) {
    if (game.status() != GameStatus::Playing) {
        return std::nullopt;
    }
    std::vector<Move> moves = game.legalMoves();
    if (moves.empty()) {
        return std::nullopt;
    }
    // 在下标 0 ~ size-1 之间均匀地取一个
    std::uniform_int_distribution<int> pick(0, static_cast<int>(moves.size()) - 1);
    return moves[pick(rng_)];
}
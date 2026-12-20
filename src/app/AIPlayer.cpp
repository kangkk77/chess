// 负责人：成员 B（电脑玩家）
#include "AIPlayer.h"

#include <optional>
#include <utility>

#include "ai/AIStrategy.h"
#include "core/ChessGame.h"

AIPlayer::AIPlayer(Side side,
                   const QString& name,
                   const ChessGame* game,
                   std::unique_ptr<AIStrategy> strategy,
                   QObject* parent)
    : Player(side, name, parent),
      game_(game),
      strategy_(std::move(strategy)) {
}

AIPlayer::~AIPlayer() = default;

void AIPlayer::startTurn() {
    if (!game_ || !strategy_) {
        return;
    }
    std::optional<Move> move = strategy_->chooseMove(*game_);
    if (move.has_value()) {
        emit moveChosen(*move);
    }
}

void AIPlayer::cancelTurn() {
    // 两档 AI 都是同步计算，没有后台线程需要取消。
}

bool AIPlayer::acceptsBoardInput() const {
    return false;
}

void AIPlayer::setGame(const ChessGame* game) {
    game_ = game;
}

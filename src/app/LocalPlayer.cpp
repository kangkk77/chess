// 负责人：成员 B（本地真人玩家）
#include "LocalPlayer.h"

LocalPlayer::LocalPlayer(Side side, const QString& name, QObject* parent) : Player(side, name, parent) {}

void LocalPlayer::startTurn(){
    active_ = true;
}

void LocalPlayer::cancelTurn() {
    active_ = false;
}

bool LocalPlayer::acceptsBoardInput() const {
    return active_;
}

void LocalPlayer::submitMove(const Move& move) {
    if (!active_) {
        return;
    }
    active_ = false;
    emit moveChosen(move);
}

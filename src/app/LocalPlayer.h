// 负责人：成员 B（本地真人玩家）
#pragma once

#include "Player.h"

class LocalPlayer: public Player {
    Q_OBJECT

    public:
        LocalPlayer(Side side, const QString& name, QObject* parent = nullptr);
        void startTurn() override;
        void cancelTurn() override;
        bool acceptsBoardInput() const override;
    
    public slots:
        void submitMove(const Move& move);
    
    private:
        bool active_ = false;
};

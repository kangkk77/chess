// 负责人：成员 B（电脑玩家）
#pragma once

#include <memory>

#include "Player.h"

class AIStrategy;
class ChessGame;

// 电脑玩家：持有 AI 策略，轮到自己时同步算出一步并通过 moveChosen 发出。
class AIPlayer : public Player {
    Q_OBJECT

public:
    AIPlayer(Side side,
             const QString& name,
             const ChessGame* game,
             std::unique_ptr<AIStrategy> strategy,
             QObject* parent = nullptr);
    ~AIPlayer() override;

    void startTurn() override;
    void cancelTurn() override;
    bool acceptsBoardInput() const override;

    void setGame(const ChessGame* game);

private:
    const ChessGame* game_ = nullptr;        // 只读关联，不负责销毁棋局
    std::unique_ptr<AIStrategy> strategy_;   // 组合关系，独占策略对象
};

// 负责人：成员 B（对局控制器）
#pragma once

#include <memory>
#include <optional>

#include <QObject>
#include <QString>

#include "GameConfig.h"
#include "Player.h"
#include "StatsRepository.h"
#include "core/ChessGame.h"
#include "core/Types.h"

// 对局控制器：拥有棋局、两个玩家和战绩仓库，负责轮流走子、悔棋、认输、存档读档和记战绩。
class GameController : public QObject {
    Q_OBJECT

public:
    explicit GameController(const QString& statsPath, QObject* parent = nullptr);

    const ChessGame& game() const;
    const GameConfig& config() const;
    const StatsRepository& stats() const;

    bool isFlipped() const;              // 人机且人执黑时翻转棋盘
    bool canAcceptBoardInput() const;    // 当前是否允许真人点棋盘走子
    bool canUndo() const;

    void startNewGame(const GameConfig& config);
    void handleMoveRequest(const Move& move);
    bool undo();
    void resign();

    bool saveGame(const QString& path, QString* error = nullptr) const;
    bool loadGame(const QString& path, QString* error = nullptr);

signals:
    void stateChanged();
    void gameFinished(GameStatus status, EndReason reason);
    void statsError(const QString& message);

private slots:
    void onMoveChosen(const Move& move);

private:
    Player* currentPlayer() const;
    void rebuildPlayers();
    void beginCurrentTurn();
    void cancelAllTurns();
    void recordGameResult();
    void saveStats();
    GameConfig configFromRecord(const QString& redName,
                                const QString& blackName,
                                const QString& modeText) const;

    ChessGame game_;
    GameConfig config_;
    StatsRepository stats_;
    std::optional<StatsRepository> statsBeforeResult_;  // 本局结算前的战绩，悔棋时恢复
    bool statsLoaded_ = false;
    std::unique_ptr<Player> redPlayer_;
    std::unique_ptr<Player> blackPlayer_;
};

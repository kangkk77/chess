// 负责人：成员 B（对局控制器）
#include "GameController.h"

#include <optional>
#include <string>

#include <QDate>
#include <QTimer>

#include "AIPlayer.h"
#include "LocalPlayer.h"
#include "ai/AIFactory.h"
#include "record/GameRecord.h"

namespace {

QString resultText(GameStatus status) {
    if (status == GameStatus::RedWin) {
        return QStringLiteral("红胜");
    }
    if (status == GameStatus::BlackWin) {
        return QStringLiteral("黑胜");
    }
    return QStringLiteral("未结束");
}

}  // namespace

GameController::GameController(const QString& statsPath, QObject* parent)
    : QObject(parent), stats_(statsPath) {
    QString error;
    statsLoaded_ = stats_.load(&error);
    if (!statsLoaded_) {
        // 构造结束后主窗口才会连接信号，等事件循环开始再提示。
        QTimer::singleShot(0, this, [this, error]() {
            emit statsError(error + QStringLiteral("\n本次战绩仅在内存中统计，原文件不会被覆盖。"));
        });
    }
    startNewGame(GameConfig{});
}

const ChessGame& GameController::game() const {
    return game_;
}

const GameConfig& GameController::config() const {
    return config_;
}

const StatsRepository& GameController::stats() const {
    return stats_;
}

bool GameController::isFlipped() const {
    return config_.mode == GameMode::HumanVsAI && config_.humanSide == Side::Black;
}

bool GameController::canAcceptBoardInput() const {
    if (game_.status() != GameStatus::Playing) {
        return false;
    }
    Player* player = currentPlayer();
    return player != nullptr && player->acceptsBoardInput();
}

bool GameController::canUndo() const {
    // 读入的终局没有本地结算记录，不能撤销其他对局的战绩。
    if (game_.status() != GameStatus::Playing && !statsBeforeResult_) {
        return false;
    }
    const std::size_t count = game_.history().size();
    if (count == 0) {
        return false;
    }
    if (config_.mode == GameMode::LocalPvP) {
        return true;
    }
    // 人机模式：人执黑且只有电脑走了第一步时不能悔棋，否则会退回电脑回合又立刻自动落子。
    return count >= 2 || config_.humanSide == Side::Red;
}

void GameController::startNewGame(const GameConfig& config) {
    cancelAllTurns();
    statsBeforeResult_.reset();
    config_ = config;
    if (config_.mode == GameMode::HumanVsAI) {
        const QString aiName = QStringLiteral("电脑（%1）")
                                   .arg(GameConfig::difficultyToString(config_.difficulty));
        if (config_.humanSide == Side::Red) {
            config_.blackName = aiName;
        } else {
            config_.redName = aiName;
        }
    }
    game_ = ChessGame{};
    rebuildPlayers();
    beginCurrentTurn();
    emit stateChanged();
}

void GameController::handleMoveRequest(const Move& move) {
    if (!canAcceptBoardInput()) {
        return;
    }
    auto* local = qobject_cast<LocalPlayer*>(currentPlayer());
    if (local != nullptr) {
        local->submitMove(move);
    }
}

bool GameController::undo() {
    if (!canUndo()) {
        return false;
    }
    cancelAllTurns();
    if (!game_.undoMove()) {
        beginCurrentTurn();
        emit stateChanged();
        return false;
    }
    if (config_.mode == GameMode::HumanVsAI &&
        game_.sideToMove() != config_.humanSide &&
        !game_.history().empty()) {
        game_.undoMove();
    }
    if (statsBeforeResult_) {
        stats_ = *statsBeforeResult_;
        statsBeforeResult_.reset();
        saveStats();
    }
    beginCurrentTurn();
    emit stateChanged();
    return true;
}

void GameController::resign() {
    if (game_.status() != GameStatus::Playing) {
        return;
    }
    cancelAllTurns();
    const Side losingSide =
        config_.mode == GameMode::HumanVsAI ? config_.humanSide : game_.sideToMove();
    game_.resign(losingSide);
    recordGameResult();
    emit stateChanged();
    emit gameFinished(game_.status(), game_.endReason());
}

bool GameController::saveGame(const QString& path, QString* error) const {
    RecordInfo info;
    info.redName = config_.redName.toStdString();
    info.blackName = config_.blackName.toStdString();
    info.mode = config_.modeKey().toStdString();
    info.date = QDate::currentDate().toString(Qt::ISODate).toStdString();
    info.result = resultText(game_.status()).toStdString();

    const GameRecord record(game_, info);
    return record.saveToFile(path, error);
}

bool GameController::loadGame(const QString& path, QString* error) {
    const std::optional<GameRecord> record = GameRecord::loadFromFile(path, error);
    if (!record.has_value()) {
        return false;
    }

    cancelAllTurns();
    const RecordInfo& info = record->info();
    config_ = configFromRecord(QString::fromStdString(info.redName),
                               QString::fromStdString(info.blackName),
                               QString::fromStdString(info.mode));
    game_ = record->toGame();
    statsBeforeResult_.reset();
    // 将死和困毙能靠重走着法还原，认输没有对应的着法，要从棋谱结果恢复。
    if (game_.status() == GameStatus::Playing) {
        if (info.result == "红胜") {
            game_.resign(Side::Black);
        } else if (info.result == "黑胜") {
            game_.resign(Side::Red);
        }
    }
    rebuildPlayers();
    if (game_.status() == GameStatus::Playing) {
        beginCurrentTurn();
    }
    emit stateChanged();
    return true;
}

void GameController::onMoveChosen(const Move& move) {
    if (game_.status() != GameStatus::Playing) {
        return;
    }
    if (!game_.makeMove(move)) {
        beginCurrentTurn();
        emit stateChanged();
        return;
    }

    if (game_.status() != GameStatus::Playing) {
        cancelAllTurns();
        recordGameResult();
        emit stateChanged();
        emit gameFinished(game_.status(), game_.endReason());
        return;
    }

    beginCurrentTurn();
    emit stateChanged();
}

Player* GameController::currentPlayer() const {
    return game_.sideToMove() == Side::Red ? redPlayer_.get() : blackPlayer_.get();
}

void GameController::rebuildPlayers() {
    if (config_.mode == GameMode::LocalPvP) {
        redPlayer_ = std::make_unique<LocalPlayer>(Side::Red, config_.redName);
        blackPlayer_ = std::make_unique<LocalPlayer>(Side::Black, config_.blackName);
    } else if (config_.humanSide == Side::Red) {
        redPlayer_ = std::make_unique<LocalPlayer>(Side::Red, config_.redName);
        blackPlayer_ = std::make_unique<AIPlayer>(
            Side::Black, config_.blackName, &game_, AIFactory::create(config_.difficulty));
    } else {
        redPlayer_ = std::make_unique<AIPlayer>(
            Side::Red, config_.redName, &game_, AIFactory::create(config_.difficulty));
        blackPlayer_ = std::make_unique<LocalPlayer>(Side::Black, config_.blackName);
    }

    connect(redPlayer_.get(), &Player::moveChosen, this, &GameController::onMoveChosen);
    connect(blackPlayer_.get(), &Player::moveChosen, this, &GameController::onMoveChosen);
}

void GameController::beginCurrentTurn() {
    if (game_.status() != GameStatus::Playing) {
        return;
    }
    Player* player = currentPlayer();
    if (player != nullptr) {
        player->startTurn();
    }
}

void GameController::cancelAllTurns() {
    if (redPlayer_) {
        redPlayer_->cancelTurn();
    }
    if (blackPlayer_) {
        blackPlayer_->cancelTurn();
    }
}

void GameController::recordGameResult() {
    const GameStatus status = game_.status();
    if (status == GameStatus::Playing) {
        return;
    }
    bool firstSideWon = false;
    if (config_.mode == GameMode::LocalPvP) {
        firstSideWon = (status == GameStatus::RedWin);
    } else {
        firstSideWon = (config_.humanSide == Side::Red && status == GameStatus::RedWin) ||
                       (config_.humanSide == Side::Black && status == GameStatus::BlackWin);
    }

    statsBeforeResult_ = stats_;
    stats_.addResult(config_.modeKey(), firstSideWon);
    saveStats();
}

void GameController::saveStats() {
    if (!statsLoaded_) {
        return;
    }
    QString error;
    if (!stats_.save(&error)) {
        emit statsError(error);
    }
}

GameConfig GameController::configFromRecord(const QString& redName,
                                            const QString& blackName,
                                            const QString& modeText) const {
    GameConfig cfg;
    cfg.redName = redName.isEmpty() ? QStringLiteral("红方") : redName;
    cfg.blackName = blackName.isEmpty() ? QStringLiteral("黑方") : blackName;

    const QString trimmed = modeText.trimmed();
    if (trimmed.startsWith(QStringLiteral("人机-"))) {
        cfg.mode = GameMode::HumanVsAI;
        const QString diffText = trimmed.mid(3);
        cfg.difficulty = GameConfig::parseDifficulty(diffText).value_or(Difficulty::Easy);
        if (cfg.redName.startsWith(QStringLiteral("电脑"))) {
            cfg.humanSide = Side::Black;
        } else {
            cfg.humanSide = Side::Red;
        }
    } else {
        cfg.mode = GameMode::LocalPvP;
    }
    return cfg;
}

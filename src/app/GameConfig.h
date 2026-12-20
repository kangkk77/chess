// 负责人：成员 B（对局配置与枚举字符串转换）
#pragma once

#include <optional>

#include <QString>

#include "ai/AIStrategy.h"
#include "core/Types.h"

// 对局模式：本地双人、人机对战
enum class GameMode { LocalPvP, HumanVsAI };

// 一局棋的配置信息，供新对局对话框、控制器、战绩统计和棋谱元信息共用。
struct GameConfig {
    GameMode mode = GameMode::LocalPvP;
    Side humanSide = Side::Red;
    Difficulty difficulty = Difficulty::Easy;
    QString redName = QStringLiteral("红方");
    QString blackName = QStringLiteral("黑方");

    // 存到战绩文件和棋谱文件里的模式名称，例如“双人”“人机-简单”“人机-普通”。
    QString modeKey() const;

    static QString modeToString(GameMode mode);
    static std::optional<GameMode> parseMode(const QString& text);

    static QString difficultyToString(Difficulty difficulty);
    static std::optional<Difficulty> parseDifficulty(const QString& text);
};

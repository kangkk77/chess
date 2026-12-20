// 负责人：成员 B（对局配置与枚举字符串转换）
#include "GameConfig.h"

QString GameConfig::modeKey() const {
    if (mode == GameMode::LocalPvP) {
        return QStringLiteral("双人");
    }
    return QStringLiteral("人机-") + difficultyToString(difficulty);
}

QString GameConfig::modeToString(GameMode mode) {
    return mode == GameMode::LocalPvP
               ? QStringLiteral("双人")
               : QStringLiteral("人机");
}

std::optional<GameMode> GameConfig::parseMode(const QString& text) {
    const QString key = text.trimmed().toLower();
    if (key == QStringLiteral("双人") || key == QStringLiteral("pvp") ||
        key == QStringLiteral("localpvp")) {
        return GameMode::LocalPvP;
    }
    if (key == QStringLiteral("人机") || key == QStringLiteral("ai") ||
        key == QStringLiteral("pve") || key == QStringLiteral("humanvsai")) {
        return GameMode::HumanVsAI;
    }
    return std::nullopt;
}

QString GameConfig::difficultyToString(Difficulty difficulty) {
    return difficulty == Difficulty::Easy
               ? QStringLiteral("简单")
               : QStringLiteral("普通");
}

std::optional<Difficulty> GameConfig::parseDifficulty(const QString& text) {
    const QString key = text.trimmed().toLower();
    if (key == QStringLiteral("简单") || key == QStringLiteral("easy")) {
        return Difficulty::Easy;
    }
    if (key == QStringLiteral("普通") || key == QStringLiteral("normal")) {
        return Difficulty::Normal;
    }
    return std::nullopt;
}

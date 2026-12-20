// 负责人：成员 B（战绩统计与 JSON 文件读写）
#include "StatsRepository.h"

#include <stdexcept>

#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QJsonValue>

int ModeStats::total() const {
    return wins + losses;
}

double ModeStats::winRate() const {
    const int games = total();
    if (games == 0) {
        return 0.0;
    }
    return 100.0 * static_cast<double>(wins) / static_cast<double>(games);
}

StatsRepository::StatsRepository(const QString& filePath)
    : filePath_(filePath) {
}

bool StatsRepository::load(QString* error) {
    QFile file(filePath_);
    if (!file.exists()) {
        stats_.clear();
        return true;
    }
    if (!file.open(QIODevice::ReadOnly)) {
        if (error) {
            *error = QStringLiteral("无法打开战绩文件：") + file.errorString();
        }
        return false;
    }
    const QByteArray data = file.readAll();
    file.close();

    try {
        parseJson(data);
    } catch (const std::invalid_argument& e) {
        if (error) {
            *error = QString::fromUtf8(e.what());
        }
        return false;
    }
    return true;
}

bool StatsRepository::save(QString* error) const {
    const QFileInfo info(filePath_);
    if (!QDir().mkpath(info.absolutePath())) {
        if (error) {
            *error = QStringLiteral("无法创建战绩目录：") + info.absolutePath();
        }
        return false;
    }

    QJsonObject root;
    for (const auto& [modeKey, stat] : stats_) {
        QJsonObject obj;
        obj.insert(QStringLiteral("wins"), stat.wins);
        obj.insert(QStringLiteral("losses"), stat.losses);
        root.insert(modeKey, obj);
    }

    QFile file(filePath_);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        if (error) {
            *error = QStringLiteral("无法写入战绩文件：") + file.errorString();
        }
        return false;
    }
    const QByteArray bytes = QJsonDocument(root).toJson(QJsonDocument::Indented);
    if (file.write(bytes) != bytes.size()) {
        if (error) {
            *error = QStringLiteral("战绩文件写入不完整：") + file.errorString();
        }
        return false;
    }
    file.close();
    return true;
}

void StatsRepository::addResult(const QString& modeKey, bool firstSideWon) {
    ModeStats& stat = stats_[modeKey];
    if (firstSideWon) {
        ++stat.wins;
    } else {
        ++stat.losses;
    }
}

ModeStats StatsRepository::statsFor(const QString& modeKey) const {
    const auto it = stats_.find(modeKey);
    if (it == stats_.end()) {
        return ModeStats{};
    }
    return it->second;
}

const std::map<QString, ModeStats>& StatsRepository::allStats() const {
    return stats_;
}

void StatsRepository::clear() {
    stats_.clear();
}

void StatsRepository::parseJson(const QByteArray& data) {
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        throw std::invalid_argument("战绩文件不是合法的 JSON 对象");
    }

    std::map<QString, ModeStats> parsed;
    const QJsonObject root = doc.object();
    for (auto it = root.begin(); it != root.end(); ++it) {
        if (!it.value().isObject()) {
            throw std::invalid_argument("战绩条目格式错误");
        }
        const QJsonObject obj = it.value().toObject();
        const int wins = obj.value(QStringLiteral("wins")).toInt(-1);
        const int losses = obj.value(QStringLiteral("losses")).toInt(-1);
        if (wins < 0 || losses < 0) {
            throw std::invalid_argument("战绩数值无效");
        }
        parsed[it.key()] = ModeStats{wins, losses};
    }
    stats_ = std::move(parsed);
}

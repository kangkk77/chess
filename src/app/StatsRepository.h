// 负责人：成员 B（战绩统计与 JSON 文件读写）
#pragma once

#include <map>

#include <QString>

// 单个模式下的胜负统计。
// 人机模式下 wins/losses 表示玩家胜/负；双人模式下表示红方胜/黑方胜。
struct ModeStats {
    int wins = 0;
    int losses = 0;

    int total() const;
    double winRate() const;   // 返回 0.0 ~ 100.0 的百分比，无对局时返回 0.0
};

// 战绩仓库：把 JSON 文件格式藏在类内部，对外只提供记录、查询、读写接口。
class StatsRepository {
public:
    explicit StatsRepository(const QString& filePath);

    // 从文件读取战绩；文件不存在视为初始空战绩并返回 true。
    // 文件损坏或格式错误时返回 false，并把原因写入 error（不会抛异常出去）。
    bool load(QString* error = nullptr);
    // 把战绩写入 JSON 文件；失败返回 false，原因写入 error。
    bool save(QString* error = nullptr) const;

    void addResult(const QString& modeKey, bool firstSideWon);
    ModeStats statsFor(const QString& modeKey) const;
    const std::map<QString, ModeStats>& allStats() const;
    void clear();

private:
    // 解析 JSON 字节内容；格式错误时抛 std::invalid_argument，由 load() 统一捕获。
    void parseJson(const QByteArray& data);

    QString filePath_;
    std::map<QString, ModeStats> stats_;   // 按模式名有序存放
};

#pragma once

#include <optional>
#include <string>
#include <vector>

#include "core/ChessGame.h"
#include "core/Types.h"

class QString;

struct RecordInfo {
    std::string redName;
    std::string blackName;
    std::string mode;// “双人”“人机-普通”等
    std::string date;
    std::string result;// “红胜”“黑胜”“未结束”
};
// 棋谱：开局局面 + 着法序列，负责棋谱文件的保存和读取。
class GameRecord {
public:
    static const std::string FORMAT_VERSION;    // 写进文件头，读档时检查
    GameRecord();                               // 空棋谱：标准开局，没有着法
    GameRecord(const ChessGame& game, const RecordInfo& info);
    // 保存成文本文件。打不开或写不进去时返回 false，原因写进 error
    bool saveToFile(const QString& path, QString* error = nullptr) const;
    // 读取棋谱文件。打不开或内容有误时返回 std::nullopt，原因写进 error
    static std::optional<GameRecord> loadFromFile(const QString& path,
                                                  QString* error = nullptr);
    const RecordInfo& info() const;
    int moveCount() const;
    ChessGame toGame() const;                   // 从开局局面走完全部着法，读档后接着下

private:
    std::string toText() const;                 // 拼出整个文件的内容
    // 解析文件内容。格式不对或有走不通的着法时抛 std::invalid_argument
    static GameRecord parse(const std::string& text);
    RecordInfo info_;
    std::string startFen_;                      // 开局局面，带轮到谁走
    std::vector<Move> moves_;
};
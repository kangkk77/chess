#include "GameRecord.h"
#include <QByteArray>
#include <QFile>
#include <QString>
#include <exception>
#include <sstream>
#include <stdexcept>
#include "Iccs.h"

const std::string GameRecord::FORMAT_VERSION = "1";

GameRecord::GameRecord() {
    startFen_ = ChessGame().toFen();
}

GameRecord::GameRecord(const ChessGame& game, const RecordInfo& info) : info_(info) {
    for (const MoveRecord& record : game.history()) {
        moves_.emplace_back(record.move);
    }
    // ChessGame 不保存开局局面，所以复制一份，一直悔棋退回到开局
    ChessGame start = game;
    while (start.undoMove()) {
    }
    startFen_ = start.toFen();
}

bool GameRecord::saveToFile(const QString& path, QString* error) const {
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        if (error != nullptr) {
            *error = QString("无法写入文件：") + path;
        }
        return false;
    }
    QByteArray data = QByteArray::fromStdString(toText());
    if (file.write(data) != data.size()) {
        if (error != nullptr) {
            *error = QString("写入文件失败：") + path;
        }
        return false;
    }
    return true;
}

std::optional<GameRecord> GameRecord::loadFromFile(const QString& path, QString* error) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        if (error != nullptr) {
            *error = QString("无法打开文件：") + path;
        }
        return std::nullopt;
    }
    std::string text = file.readAll().toStdString();
    try {
        return parse(text);
    } catch (const std::exception& e) {
        if (error != nullptr) {
            *error = QString::fromStdString(e.what());
        }
        return std::nullopt;
    }
}

const RecordInfo& GameRecord::info() const {
    return info_;
}

int GameRecord::moveCount() const {
    return static_cast<int>(moves_.size());
}

ChessGame GameRecord::toGame() const {
    ChessGame game = ChessGame::fromFen(startFen_);
    for (const Move& move : moves_) {
        game.makeMove(move);
    }
    return game;
}

std::string GameRecord::toText() const {
    std::ostringstream out;
    out << "[Version \"" << FORMAT_VERSION << "\"]\n";
    out << "[Red \"" << info_.redName << "\"]\n";
    out << "[Black \"" << info_.blackName << "\"]\n";
    out << "[Mode \"" << info_.mode << "\"]\n";
    out << "[Date \"" << info_.date << "\"]\n";
    out << "[Result \"" << info_.result << "\"]\n";
    out << "[FEN \"" << startFen_ << "\"]\n";
    // 一行一个回合
    for (int i = 0; i < moveCount(); i += 2) {
        out << (i / 2 + 1) << ". " << iccs::toString(moves_[i]);
        if (i + 1 < moveCount()) {
            out << " " << iccs::toString(moves_[i + 1]);
        }
        out << "\n";
    }
    return out.str();
}

GameRecord GameRecord::parse(const std::string& text) {
    GameRecord record;
    std::string version;
    bool hasFen = false;

    std::istringstream in(text);
    std::string line;
    while (std::getline(in, line)) {
        // Windows 记事本保存的文件每行末尾多一个 '\r'，去掉
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        if (line[0] == '[') {
            // 文件头，形如 [Red "张三"]：名字在 '[' 和空格之间，值在两个引号之间
            std::size_t space = line.find(' ');
            std::size_t firstQuote = line.find('"');
            std::size_t lastQuote = line.rfind('"');
            if (line.back() != ']' || space == std::string::npos
                || firstQuote == std::string::npos || lastQuote == firstQuote) {
                throw std::invalid_argument("文件头格式错误：" + line);
            }
            std::string key = line.substr(1, space - 1);
            std::string value = line.substr(firstQuote + 1, lastQuote - firstQuote - 1);
            if (key == "Version") {
                version = value;
            } else if (key == "Red") {
                record.info_.redName = value;
            } else if (key == "Black") {
                record.info_.blackName = value;
            } else if (key == "Mode") {
                record.info_.mode = value;
            } else if (key == "Date") {
                record.info_.date = value;
            } else if (key == "Result") {
                record.info_.result = value;
            } else if (key == "FEN") {
                record.startFen_ = value;
                hasFen = true;
            }
        } else {
            std::istringstream words(line);
            std::string word;
            while (words >> word) {
                if (word.back() != '.') {
                    record.moves_.emplace_back(iccs::parse(word));
                }
            }
        }
    }

    if (version.empty()) {
        throw std::invalid_argument("棋谱缺少版本号，可能不是本程序保存的文件");
    }
    if (version != FORMAT_VERSION) {
        throw std::invalid_argument("不支持的棋谱版本：" + version);
    }
    if (!hasFen) {
        throw std::invalid_argument("棋谱缺少开局局面（FEN）");
    }

    // 从开局局面一步步重走，走不通说明文件被改坏了
    ChessGame game = ChessGame::fromFen(record.startFen_);
    for (int i = 0; i < record.moveCount(); ++i) {
        if (!game.makeMove(record.moves_[i])) {
            throw std::invalid_argument("第 " + std::to_string(i + 1) + " 步走法不合法："
                                        + iccs::toString(record.moves_[i]));
        }
    }
    return record;
}
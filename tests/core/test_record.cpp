// 负责人：成员 A（ICCS 坐标和棋谱文件读写的测试）
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QString>
#include <QTemporaryDir>

#include "core/Board.h"
#include "core/ChessGame.h"
#include "core/PieceFactory.h"
#include "core/Types.h"
#include "record/GameRecord.h"
#include "record/Iccs.h"

namespace {

int failures = 0;

// 条件不成立就记一次失败，并打印是哪一条。
void check(bool ok, const char* what) {
    if (!ok) {
        ++failures;
        std::cerr << "FAILED: " << what << '\n';
    }
}

// 在棋盘上摆一个棋子：fenChar 是 FEN 字母，大写红方，小写黑方。
void put(Board& board, char fenChar, int row, int col) {
    board.placePiece(Position{row, col}, PieceFactory::fromFenChar(fenChar));
}

// iccs::parse() 对错误坐标应抛出 std::invalid_argument。
bool parseThrowsInvalidArgument(const std::string& text) {
    try {
        iccs::parse(text);
    } catch (const std::invalid_argument&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

// 把文本按 UTF-8 写入文件。
bool writeTextFile(const QString& path, const QString& text) {
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    QByteArray data = text.toUtf8();
    return file.write(data) == data.size();
}

// 检查读档失败：返回空、error 不为空，且 error 传 nullptr 时不崩溃。
void expectLoadFails(const QString& path, const char* what) {
    QString error;
    std::optional<GameRecord> withError = GameRecord::loadFromFile(path, &error);
    check(!withError.has_value(), what);
    check(!error.isEmpty(), what);
    std::optional<GameRecord> withoutError = GameRecord::loadFromFile(path, nullptr);
    check(!withoutError.has_value(), what);
}

// 检查存档失败：返回 false、error 不为空，且 error 传 nullptr 时不崩溃。
void expectSaveFails(const GameRecord& record, const QString& path, const char* what) {
    QString error;
    check(!record.saveToFile(path, &error), what);
    check(!error.isEmpty(), what);
    check(!record.saveToFile(path, nullptr), what);
}

RecordInfo makeInfo() {
    RecordInfo info;
    info.redName = "张三";
    info.blackName = "电脑（普通）";
    info.mode = "人机-普通";
    info.date = "2026-12-16";
    info.result = "红胜";
    return info;
}

void testIccs() {
    // 标准示例：h2 (row 7, col 7) 到 e2 (row 7, col 4)。
    const Move cannonMove{Position{7, 7}, Position{7, 4}};
    check(iccs::toString(cannonMove) == "h2e2", "ICCS 输出应得到 h2e2");
    check(iccs::parse("h2e2") == cannonMove, "ICCS 解析 h2e2 应得到正确走法");

    // 棋盘四个角：左上 (0,0)=a9、右上 (0,8)=i9、左下 (9,0)=a0、右下 (9,8)=i0。
    const Move cornerMoves[] = {
        Move{Position{0, 0}, Position{9, 8}},  // a9 -> i0
        Move{Position{0, 8}, Position{9, 0}},  // i9 -> a0
        Move{Position{9, 0}, Position{0, 8}},  // a0 -> i9
        Move{Position{9, 8}, Position{0, 0}},  // i0 -> a9
    };
    const char* cornerTexts[] = {"a9i0", "i9a0", "a0i9", "i0a9"};
    for (int i = 0; i < 4; ++i) {
        check(iccs::toString(cornerMoves[i]) == cornerTexts[i],
              "四个角的走法应输出正确的 ICCS 坐标");
        check(iccs::parse(cornerTexts[i]) == cornerMoves[i],
              "四个角的 ICCS 坐标应解析回正确走法");
        check(iccs::parse(iccs::toString(cornerMoves[i])) == cornerMoves[i],
              "ICCS 走法转成字符串再解析应还原");
        check(iccs::toString(iccs::parse(cornerTexts[i])) == cornerTexts[i],
              "ICCS 字符串解析后再输出应还原");
    }

    check(parseThrowsInvalidArgument(""), "空字符串应抛出 invalid_argument");
    check(parseThrowsInvalidArgument("h2e"), "长度为 3 的坐标应抛出 invalid_argument");
    check(parseThrowsInvalidArgument("h2e22"), "长度为 5 的坐标应抛出 invalid_argument");
    check(parseThrowsInvalidArgument("j2e2"), "列字母超出范围应抛出 invalid_argument");
    check(parseThrowsInvalidArgument("h2j2"), "终点列字母超出范围应抛出 invalid_argument");
    check(parseThrowsInvalidArgument("h:e2"), "数字位超出范围应抛出 invalid_argument");
    check(parseThrowsInvalidArgument("h2e:"), "终点数字超出范围应抛出 invalid_argument");
    check(parseThrowsInvalidArgument("H2E2"), "大写字母应抛出 invalid_argument");
    check(parseThrowsInvalidArgument("h2E2"), "终点大写字母应抛出 invalid_argument");
}

void testStandardOpeningSaveLoad(const QString& dirPath) {
    // 标准开局着法，共 3 步（奇数，且第 3 步吃子）：
    //   1. 红炮 h2e2：(7,7)->(7,4)，第 7 行 5、6 列为空，合法；
    //   2. 黑马 h9g7：(0,7)->(2,6)，马腿 (1,7) 为空，合法；
    //   3. 红炮 e2e6：(7,4)->(3,4)，隔红兵 (6,4) 作炮架吃黑卒 (3,4)，
    //      中间 (5,4)、(4,4) 为空，合法。
    ChessGame game;
    check(game.makeMove(Move{Position{7, 7}, Position{7, 4}}), "红炮 h2e2 应合法");
    check(game.makeMove(Move{Position{0, 7}, Position{2, 6}}), "黑马 h9g7 应合法");
    check(game.makeMove(Move{Position{7, 4}, Position{3, 4}}), "红炮 e2e6 吃黑卒应合法");
    check(game.history().size() == 3, "测试局面应正好走了 3 步");
    check(game.history().back().captured.has_value()
              && game.history().back().captured.value() == PieceType::Soldier,
          "第 3 步吃掉的应是黑卒");

    const RecordInfo info = makeInfo();
    const std::string beforeFen = game.toFen();
    const Side beforeSide = game.sideToMove();
    const int beforeHistorySize = static_cast<int>(game.history().size());

    // 构造 GameRecord 会把 game 复制一份再悔棋求开局，不应改动原棋局。
    GameRecord record(game, info);
    check(game.toFen() == beforeFen, "构造 GameRecord 不应修改原棋局棋盘和走子方");
    check(game.sideToMove() == beforeSide, "构造 GameRecord 不应修改原棋局走子方");
    check(static_cast<int>(game.history().size()) == beforeHistorySize,
          "构造 GameRecord 不应修改原棋局历史");
    check(record.moveCount() == 3, "棋谱 moveCount 应为 3");

    const QString path = dirPath + "/standard_record.txt";
    QString error;
    check(record.saveToFile(path, &error), "标准棋谱保存应成功");
    std::optional<GameRecord> loaded = GameRecord::loadFromFile(path, &error);
    check(loaded.has_value(), "标准棋谱读取应成功");
    if (!loaded.has_value()) {
        return;
    }

    check(loaded->info().redName == "张三", "读回的红方名字应保持中文一致");
    check(loaded->info().blackName == "电脑（普通）", "读回的黑方名字应保持中文一致");
    check(loaded->info().mode == "人机-普通", "读回的模式应保持中文一致");
    check(loaded->info().date == "2026-12-16", "读回的日期应一致");
    check(loaded->info().result == "红胜", "读回的结果应保持中文一致");
    check(loaded->moveCount() == 3, "读回棋谱的 moveCount 应为 3");

    ChessGame loadedGame = loaded->toGame();
    check(loadedGame.toFen() == game.toFen(), "读回棋局的最终局面应和原棋局一致");
    check(loadedGame.history().size() == game.history().size(),
          "读回棋局的历史步数应和原棋局一致");
    if (loadedGame.history().size() == game.history().size()) {
        for (int i = 0; i < static_cast<int>(game.history().size()); ++i) {
            const MoveRecord& original = game.history()[i];
            const MoveRecord& replay = loadedGame.history()[i];
            check(replay.move == original.move, "读回的第 i 步走法应与原来一致");
            check(replay.moved == original.moved, "读回的第 i 步棋子种类应与原来一致");
            check(replay.captured == original.captured, "读回的第 i 步吃子记录应与原来一致");
            check(replay.givesCheck == original.givesCheck,
                  "读回的第 i 步将军标记应与原来一致");
        }
    }

    // 第 3 步是红方走的，所以读回后轮到黑方；黑卒 a6a5 即 (3,0)->(4,0) 空一格向前，合法。
    check(loadedGame.sideToMove() == Side::Black, "读回后应轮到黑方走");
    check(loadedGame.makeMove(Move{Position{3, 0}, Position{4, 0}}),
          "读回的棋局应能继续走黑卒 a6a5");
}

void testNonStandardBlackFirstSaveLoad(const QString& dirPath) {
    // 非标准局面且黑方先走：
    //   红帅 (9,4)、黑将 (0,3)、红车 (7,0)、黑车 (2,8)。
    //   两个将不同列，没有将帅照面，红方也没有被将军。
    //   黑车 (2,8)->(2,0)：第 2 行第 1~7 列都为空，合法；
    //   红车 (7,0)->(7,5)：第 7 行第 1~4 列都为空，合法。
    Board board;
    put(board, 'K', 9, 4);
    put(board, 'k', 0, 3);
    put(board, 'R', 7, 0);
    put(board, 'r', 2, 8);
    ChessGame game(board, Side::Black);
    check(game.sideToMove() == Side::Black, "自定义局面应轮到黑方先走");
    check(game.status() == GameStatus::Playing, "自定义局面应处于对局中");
    check(game.makeMove(Move{Position{2, 8}, Position{2, 0}}), "黑车 (2,8)->(2,0) 应合法");
    check(game.makeMove(Move{Position{7, 0}, Position{7, 5}}), "红车 (7,0)->(7,5) 应合法");

    RecordInfo info;
    info.redName = "红方";
    info.blackName = "黑方";
    info.mode = "双人";
    info.date = "2026-12-16";
    info.result = "未结束";
    GameRecord record(game, info);

    const QString path = dirPath + "/black_first.txt";
    QString error;
    check(record.saveToFile(path, &error), "黑方先走的非标准棋谱保存应成功");
    std::optional<GameRecord> loaded = GameRecord::loadFromFile(path, &error);
    check(loaded.has_value(), "黑方先走的非标准棋谱读取应成功");
    if (!loaded.has_value()) {
        return;
    }
    check(loaded->moveCount() == 2, "黑方先走棋谱应保存 2 步");
    ChessGame loadedGame = loaded->toGame();
    check(loadedGame.toFen() == game.toFen(), "黑方先走棋谱读回局面应一致");
    check(loadedGame.sideToMove() == game.sideToMove(), "黑方先走棋谱读回走子方应一致");
    check(loadedGame.history().size() == 2, "黑方先走棋谱读回历史应为 2 步");
    if (loadedGame.history().size() == 2) {
        check(loadedGame.history()[0].move == Move{Position{2, 8}, Position{2, 0}},
              "黑方先走棋谱第 1 步应是黑车走法");
        check(loadedGame.history()[1].move == Move{Position{7, 0}, Position{7, 5}},
              "黑方先走棋谱第 2 步应是红车走法");
    }
}

void testNoMovesAndResignedRecord(const QString& dirPath) {
    {
        // 默认构造的棋谱应是标准开局、没有着法和信息字段。
        GameRecord empty;
        check(empty.moveCount() == 0, "默认构造的棋谱应没有着法");
        check(empty.toGame().toFen() == ChessGame().toFen(),
              "默认构造的棋谱应是标准开局");
        check(empty.info().redName.empty() && empty.info().blackName.empty()
                  && empty.info().mode.empty() && empty.info().date.empty()
                  && empty.info().result.empty(),
              "默认构造的棋谱信息字段应为空");

        const QString path = dirPath + "/empty_record.txt";
        QString error;
        check(empty.saveToFile(path, &error), "没有着法的棋谱保存应成功");
        std::optional<GameRecord> loaded = GameRecord::loadFromFile(path, &error);
        check(loaded.has_value(), "没有着法的棋谱读取应成功");
        if (loaded.has_value()) {
            check(loaded->moveCount() == 0, "读回的没有着法棋谱仍应没有着法");
            check(loaded->toGame().toFen() == ChessGame().toFen(),
                  "读回的空棋谱仍应是标准开局");
        }
    }
    {
        // 标准开局红炮走一步后红方认输：棋谱只记录着法，结果写在 info().result。
        ChessGame game;
        check(game.makeMove(Move{Position{7, 7}, Position{7, 4}}), "红炮 h2e2 应合法");
        game.resign(Side::Red);
        check(game.status() == GameStatus::BlackWin
                  && game.endReason() == EndReason::Resign,
              "认输后应判黑方胜、原因为认输");

        RecordInfo info = makeInfo();
        info.result = "黑胜";
        GameRecord record(game, info);
        check(record.moveCount() == 1, "认输对局棋谱应记录认输前的 1 步");

        const QString path = dirPath + "/resigned_record.txt";
        QString error;
        check(record.saveToFile(path, &error), "已经认输的对局棋谱保存应成功");
        std::optional<GameRecord> loaded = GameRecord::loadFromFile(path, &error);
        check(loaded.has_value(), "已经认输的对局棋谱读取应成功");
        if (loaded.has_value()) {
            check(loaded->moveCount() == 1, "读回认输对局应保留 1 步着法");
            check(loaded->info().result == "黑胜", "读回认输对局的结果应为黑胜");
            check(loaded->toGame().toFen() == game.toFen(),
                  "读回认输对局的棋盘和走子方应一致");
        }
    }
}

void testChineseAndSpacePath(const QString& dirPath) {
    ChessGame game;
    check(game.makeMove(Move{Position{7, 7}, Position{7, 4}}), "红炮 h2e2 应合法");
    GameRecord record(game, makeInfo());

    // 路径中包含中文目录名、空格和中文文件名。
    const QString path = dirPath + "/中文 目录/我的 棋谱.txt";
    QDir().mkpath(dirPath + "/中文 目录");

    QString error;
    check(record.saveToFile(path, &error), "中文和空格路径保存应成功");
    std::optional<GameRecord> loaded = GameRecord::loadFromFile(path, &error);
    check(loaded.has_value(), "中文和空格路径读取应成功");
    if (loaded.has_value()) {
        check(loaded->moveCount() == 1, "中文路径读回的棋谱步数应一致");
        check(loaded->info().redName == "张三", "中文路径读回的红方名字应一致");
        check(loaded->toGame().toFen() == game.toFen(), "中文路径读回的局面应一致");
    }
}

void testFlexibleFileFormat(const QString& dirPath) {
    // 文件使用 \r\n 换行、中间有空行、并带一个不认识的 [Unknown ...] 文件头。
    // 着法 h2e2、h9g7 是标准开局下确认合法的红炮、黑马走法。
    const QString standardFen = QString::fromStdString(ChessGame().toFen());
    QString content;
    content += QStringLiteral("[Version \"1\"]\r\n");
    content += QStringLiteral("[Unknown \"不认识的字段\"]\r\n");
    content += QStringLiteral("\r\n");
    content += QStringLiteral("[Red \"李四\"]\r\n");
    content += QStringLiteral("[Black \"王五\"]\r\n");
    content += QStringLiteral("[Mode \"双人\"]\r\n");
    content += QStringLiteral("[Date \"2026-12-16\"]\r\n");
    content += QStringLiteral("[Result \"未结束\"]\r\n");
    content += QStringLiteral("[FEN \"") + standardFen + QStringLiteral("\"]\r\n");
    content += QStringLiteral("\r\n");
    content += QStringLiteral("1. h2e2 h9g7\r\n");

    const QString path = dirPath + "/flexible_format.txt";
    check(writeTextFile(path, content), "应能写入 CRLF 和特殊格式测试文件");
    QString error;
    std::optional<GameRecord> loaded = GameRecord::loadFromFile(path, &error);
    check(loaded.has_value(), "含 CRLF、空行和未知文件头的棋谱应能读取");
    if (loaded.has_value()) {
        check(loaded->info().redName == "李四", "特殊格式棋谱红方名字应正确");
        check(loaded->info().blackName == "王五", "特殊格式棋谱黑方名字应正确");
        check(loaded->info().mode == "双人", "特殊格式棋谱模式应正确");
        check(loaded->info().date == "2026-12-16", "特殊格式棋谱日期应正确");
        check(loaded->info().result == "未结束", "特殊格式棋谱结果应正确");
        check(loaded->moveCount() == 2, "特殊格式棋谱应读出 2 步着法");
        ChessGame game = loaded->toGame();
        check(game.history().size() == 2, "特殊格式棋谱读回历史应为 2 步");
        if (game.history().size() == 2) {
            check(game.history()[0].move == Move{Position{7, 7}, Position{7, 4}},
                  "特殊格式棋谱第 1 步应是红炮 h2e2");
            check(game.history()[1].move == Move{Position{0, 7}, Position{2, 6}},
                  "特殊格式棋谱第 2 步应是黑马 h9g7");
        }
    }
}

void testErrorCases(const QString& dirPath) {
    const QString standardFen = QString::fromStdString(ChessGame().toFen());
    GameRecord validRecord;

    // 文件不存在。
    expectLoadFails(dirPath + "/no_such_file.txt", "文件不存在时应读档失败");

    // 写到不存在的目录。
    expectSaveFails(validRecord, dirPath + "/no_such_dir/record.txt",
                    "写到不存在的目录时应保存失败");

    // 空文件。
    const QString emptyPath = dirPath + "/empty_file.txt";
    check(writeTextFile(emptyPath, QString()), "应能创建空文件");
    expectLoadFails(emptyPath, "空文件应读档失败");

    // 缺少版本号。
    const QString noVersionPath = dirPath + "/no_version.txt";
    check(writeTextFile(noVersionPath,
                        QStringLiteral("[Red \"张三\"]\n[FEN \"") + standardFen
                            + QStringLiteral("\"]\n1. h2e2\n")),
          "应能创建缺少版本号的文件");
    expectLoadFails(noVersionPath, "缺少版本号应读档失败");

    // 版本号不对。
    const QString badVersionPath = dirPath + "/bad_version.txt";
    check(writeTextFile(badVersionPath,
                        QStringLiteral("[Version \"2\"]\n[FEN \"") + standardFen
                            + QStringLiteral("\"]\n1. h2e2\n")),
          "应能创建版本号不对的文件");
    expectLoadFails(badVersionPath, "版本号不对应读档失败");

    // 缺少 FEN。
    const QString noFenPath = dirPath + "/no_fen.txt";
    check(writeTextFile(noFenPath,
                        QStringLiteral("[Version \"1\"]\n[Red \"张三\"]\n1. h2e2\n")),
          "应能创建缺少 FEN 的文件");
    expectLoadFails(noFenPath, "缺少 FEN 应读档失败");

    // FEN 写错。
    const QString badFenPath = dirPath + "/bad_fen.txt";
    check(writeTextFile(badFenPath,
                        QStringLiteral("[Version \"1\"]\n[FEN \"9/9/9 w\"]\n")),
          "应能创建 FEN 写错的文件");
    expectLoadFails(badFenPath, "FEN 写错应读档失败");

    // 文件头格式错误（缺少右方括号）。
    const QString badHeaderPath = dirPath + "/bad_header.txt";
    check(writeTextFile(badHeaderPath,
                        QStringLiteral("[Version \"1\"\n[FEN \"") + standardFen
                            + QStringLiteral("\"]\n")),
          "应能创建文件头格式错误的文件");
    expectLoadFails(badHeaderPath, "文件头格式错误应读档失败");

    // 着法坐标写错。
    const QString badCoordPath = dirPath + "/bad_coord.txt";
    check(writeTextFile(badCoordPath,
                        QStringLiteral("[Version \"1\"]\n[FEN \"") + standardFen
                            + QStringLiteral("\"]\n1. z9z9\n")),
          "应能创建着法坐标写错的文件");
    expectLoadFails(badCoordPath, "着法坐标写错应读档失败");

    // 某一步走法不合法：h2e5 的起点、终点都在棋盘内，但红炮不能斜走。
    const QString illegalMovePath = dirPath + "/illegal_move.txt";
    check(writeTextFile(illegalMovePath,
                        QStringLiteral("[Version \"1\"]\n[FEN \"") + standardFen
                            + QStringLiteral("\"]\n1. h2e5\n")),
          "应能创建走法不合法的文件");
    expectLoadFails(illegalMovePath, "某一步走法不合法应读档失败");

    // 随便一段文字。
    const QString plainTextPath = dirPath + "/plain_text.txt";
    check(writeTextFile(plainTextPath,
                        QStringLiteral("这只是一段随便写的文字\n不是棋谱文件\n")),
          "应能创建随便一段文字的文件");
    expectLoadFails(plainTextPath, "随便一段文字应读档失败");
}

}  // namespace

int main() {
    QTemporaryDir tempDir;
    check(tempDir.isValid(), "应能创建 QTemporaryDir 临时目录");
    if (!tempDir.isValid()) {
        return 1;
    }
    const QString dirPath = tempDir.path();

    testIccs();
    testStandardOpeningSaveLoad(dirPath);
    testNonStandardBlackFirstSaveLoad(dirPath);
    testNoMovesAndResignedRecord(dirPath);
    testChineseAndSpacePath(dirPath);
    testFlexibleFileFormat(dirPath);
    testErrorCases(dirPath);

    if (failures == 0) {
        std::cout << "all passed\n";
    }
    return failures == 0 ? 0 : 1;
}

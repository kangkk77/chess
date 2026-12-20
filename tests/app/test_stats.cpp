// 负责人：成员 B（战绩仓库读写测试）
#include <cmath>
#include <iostream>

#include <QCoreApplication>
#include <QFile>
#include <QString>
#include <QTemporaryDir>

#include "app/GameController.h"
#include "app/StatsRepository.h"

namespace {

int failures = 0;

void check(bool ok, const char* what) {
    if (!ok) {
        std::cerr << "FAIL: " << what << '\n';
        ++failures;
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    QCoreApplication app(argc, argv);
    QTemporaryDir dir;
    check(dir.isValid(), "temp dir created");
    const QString path = dir.filePath(QStringLiteral("stats.json"));

    StatsRepository repo(path);
    QString error;
    check(repo.load(&error), "missing file loads as empty");
    check(repo.allStats().empty(), "initial stats empty");

    repo.addResult(QStringLiteral("双人"), true);
    repo.addResult(QStringLiteral("双人"), false);
    repo.addResult(QStringLiteral("人机-简单"), true);
    check(repo.save(&error), "save succeeds");

    StatsRepository loaded(path);
    check(loaded.load(&error), "reload succeeds");
    const ModeStats pvp = loaded.statsFor(QStringLiteral("双人"));
    check(pvp.wins == 1 && pvp.losses == 1 && pvp.total() == 2, "pvp counts match");
    check(std::fabs(pvp.winRate() - 50.0) < 0.001, "pvp win rate is 50%");

    const ModeStats easy = loaded.statsFor(QStringLiteral("人机-简单"));
    check(easy.wins == 1 && easy.losses == 0, "easy ai counts match");
    check(std::fabs(easy.winRate() - 100.0) < 0.001, "easy ai win rate is 100%");

    const QString mode = QStringLiteral("双人");
    const QString record = dir.filePath(QStringLiteral("game.xq"));
    GameController controller(path);
    controller.handleMoveRequest(Move{{6, 0}, {5, 0}});
    controller.resign();
    check(controller.stats().statsFor(mode).wins == 2, "black resigned");
    check(controller.undo(), "undo after resignation");
    check(loaded.load() && loaded.statsFor(mode).total() == 2, "undo removes result on disk");
    controller.handleMoveRequest(Move{{6, 0}, {5, 0}});
    controller.handleMoveRequest(Move{{3, 0}, {4, 0}});
    controller.resign();
    check(loaded.load() && loaded.statsFor(mode).total() == 3 &&
          loaded.statsFor(mode).losses == 2, "only the final result counts");
    check(controller.saveGame(record), "save red resignation");
    check(controller.loadGame(record), "load red resignation");
    check(controller.game().status() == GameStatus::BlackWin &&
          controller.game().endReason() == EndReason::Resign &&
          !controller.canAcceptBoardInput() && !controller.undo(), "resigned game stays finished");
    check(controller.stats().statsFor(mode).total() == 3, "load does not count again");

    QFile bad(path);
    check(bad.open(QIODevice::WriteOnly | QIODevice::Truncate), "write bad file");
    bad.write("{not valid json");
    bad.close();

    StatsRepository badRepo(path);
    check(!badRepo.load(&error), "corrupted json returns false");
    check(!error.isEmpty(), "error message filled");

    GameController damaged(path);
    bool warned = false;
    QObject::connect(&damaged, &GameController::statsError,
                     [&](const QString& message) { warned = !message.isEmpty(); });
    QCoreApplication::processEvents();
    check(warned, "startup warning reaches listener");
    damaged.resign();
    check(bad.open(QIODevice::ReadOnly) && bad.readAll() == "{not valid json",
          "damaged stats file is preserved");

    return failures == 0 ? 0 : 1;
}

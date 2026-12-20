// 负责人：成员 B（战绩仓库读写测试）
#include <cmath>
#include <iostream>

#include <QFile>
#include <QString>
#include <QTemporaryDir>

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

int main() {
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

    QFile bad(path);
    check(bad.open(QIODevice::WriteOnly | QIODevice::Truncate), "write bad file");
    bad.write("{not valid json");
    bad.close();

    StatsRepository badRepo(path);
    check(!badRepo.load(&error), "corrupted json returns false");
    check(!error.isEmpty(), "error message filled");

    return failures == 0 ? 0 : 1;
}

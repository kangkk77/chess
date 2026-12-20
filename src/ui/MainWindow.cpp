// 负责人：成员 B（主窗口）
#include "MainWindow.h"

#include <QAction>
#include <QDialog>
#include <QFileDialog>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QStandardPaths>
#include <QStatusBar>
#include <QToolBar>

#include "BoardWidget.h"
#include "NewGameDialog.h"
#include "StatsDialog.h"
#include "app/GameController.h"

namespace {

QString endReasonText(EndReason reason) {
    if (reason == EndReason::Checkmate) {
        return QStringLiteral("将死");
    }
    if (reason == EndReason::Stalemate) {
        return QStringLiteral("困毙");
    }
    if (reason == EndReason::Resign) {
        return QStringLiteral("认输");
    }
    return QString();
}

}  // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("中国象棋对战系统"));
    resize(760, 820);

    const QString statsPath =
        QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) +
        QStringLiteral("/stats.json");
    controller_ = new GameController(statsPath, this);

    boardWidget_ = new BoardWidget(this);
    boardWidget_->setGame(&controller_->game());
    setCentralWidget(boardWidget_);

    createActions();

    connect(boardWidget_, &BoardWidget::moveRequested,
            controller_, &GameController::handleMoveRequest);
    connect(controller_, &GameController::stateChanged,
            this, &MainWindow::refreshUi);
    connect(controller_, &GameController::gameFinished,
            this, &MainWindow::onGameFinished);
    connect(controller_, &GameController::statsError,
            this, &MainWindow::onStatsError);

    refreshUi();
}

void MainWindow::createActions() {
    auto* newGameAction = new QAction(QStringLiteral("新对局"), this);
    undoAction_ = new QAction(QStringLiteral("悔棋"), this);
    resignAction_ = new QAction(QStringLiteral("认输"), this);
    auto* saveAction = new QAction(QStringLiteral("保存棋谱"), this);
    auto* loadAction = new QAction(QStringLiteral("读取棋谱"), this);
    auto* statsAction = new QAction(QStringLiteral("战绩统计"), this);
    auto* quitAction = new QAction(QStringLiteral("退出"), this);

    connect(newGameAction, &QAction::triggered, this, &MainWindow::onNewGame);
    connect(undoAction_, &QAction::triggered, this, &MainWindow::onUndo);
    connect(resignAction_, &QAction::triggered, this, &MainWindow::onResign);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveGame);
    connect(loadAction, &QAction::triggered, this, &MainWindow::onLoadGame);
    connect(statsAction, &QAction::triggered, this, &MainWindow::onShowStats);
    connect(quitAction, &QAction::triggered, this, &QWidget::close);

    QMenu* gameMenu = menuBar()->addMenu(QStringLiteral("对局"));
    gameMenu->addAction(newGameAction);
    gameMenu->addAction(undoAction_);
    gameMenu->addAction(resignAction_);
    gameMenu->addSeparator();
    gameMenu->addAction(quitAction);

    QMenu* fileMenu = menuBar()->addMenu(QStringLiteral("文件"));
    fileMenu->addAction(saveAction);
    fileMenu->addAction(loadAction);

    QMenu* statsMenu = menuBar()->addMenu(QStringLiteral("统计"));
    statsMenu->addAction(statsAction);

    QToolBar* toolBar = addToolBar(QStringLiteral("操作"));
    toolBar->setMovable(false);
    toolBar->addAction(newGameAction);
    toolBar->addAction(undoAction_);
    toolBar->addAction(resignAction_);
    toolBar->addSeparator();
    toolBar->addAction(saveAction);
    toolBar->addAction(loadAction);
    toolBar->addSeparator();
    toolBar->addAction(statsAction);
}

void MainWindow::onNewGame() {
    NewGameDialog dialog(controller_->config(), this);
    if (dialog.exec() == QDialog::Accepted) {
        controller_->startNewGame(dialog.config());
    }
}

void MainWindow::onUndo() {
    controller_->undo();
}

void MainWindow::onResign() {
    const auto answer = QMessageBox::question(
        this,
        QStringLiteral("确认认输"),
        QStringLiteral("确定要认输吗？"),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);
    if (answer == QMessageBox::Yes) {
        controller_->resign();
    }
}

void MainWindow::onSaveGame() {
    const QString path = QFileDialog::getSaveFileName(
        this,
        QStringLiteral("保存棋谱"),
        QString(),
        QStringLiteral("象棋棋谱 (*.xq *.txt);;所有文件 (*)"));
    if (path.isEmpty()) {
        return;
    }
    QString error;
    if (!controller_->saveGame(path, &error)) {
        QMessageBox::warning(this, QStringLiteral("保存失败"), error);
        return;
    }
    statusBar()->showMessage(QStringLiteral("已保存棋谱：") + path, 3000);
}

void MainWindow::onLoadGame() {
    const QString path = QFileDialog::getOpenFileName(
        this,
        QStringLiteral("读取棋谱"),
        QString(),
        QStringLiteral("象棋棋谱 (*.xq *.txt);;所有文件 (*)"));
    if (path.isEmpty()) {
        return;
    }
    QString error;
    if (!controller_->loadGame(path, &error)) {
        QMessageBox::warning(this, QStringLiteral("读取失败"), error);
        return;
    }
    statusBar()->showMessage(QStringLiteral("已读取棋谱：") + path, 3000);
}

void MainWindow::onShowStats() {
    StatsDialog dialog(controller_->stats(), this);
    dialog.exec();
}

void MainWindow::onGameFinished(GameStatus status, EndReason reason) {
    const QString winner = status == GameStatus::RedWin
                               ? QStringLiteral("红方胜")
                               : QStringLiteral("黑方胜");
    const QString detail = endReasonText(reason);
    QMessageBox::information(
        this,
        QStringLiteral("对局结束"),
        detail.isEmpty() ? winner : QStringLiteral("%1（%2）").arg(winner, detail));
}

void MainWindow::onStatsError(const QString& message) {
    QMessageBox::warning(this, QStringLiteral("战绩文件错误"), message);
}

void MainWindow::refreshUi() {
    boardWidget_->setFlipped(controller_->isFlipped());
    boardWidget_->setInputEnabled(controller_->canAcceptBoardInput());
    boardWidget_->clearSelection();
    boardWidget_->update();

    undoAction_->setEnabled(controller_->canUndo());
    resignAction_->setEnabled(controller_->game().status() == GameStatus::Playing);
    statusBar()->showMessage(buildStatusText());
}

QString MainWindow::buildStatusText() const {
    const GameConfig& cfg = controller_->config();
    const ChessGame& game = controller_->game();
    const QString header = QStringLiteral("[%1] 红：%2  vs  黑：%3  |  ")
                               .arg(cfg.modeKey(), cfg.redName, cfg.blackName);

    if (game.status() != GameStatus::Playing) {
        const QString winner = game.status() == GameStatus::RedWin
                                   ? QStringLiteral("红方胜")
                                   : QStringLiteral("黑方胜");
        return header + QStringLiteral("对局结束：%1（%2）")
                            .arg(winner, endReasonText(game.endReason()));
    }

    const QString turn = game.sideToMove() == Side::Red
                             ? QStringLiteral("轮到红方")
                             : QStringLiteral("轮到黑方");
    if (game.isInCheck()) {
        return header + turn + QStringLiteral("（将军！）");
    }
    return header + turn;
}

//负责人：成员B的主窗口
// 负责人：成员 B（主窗口）
#pragma once

#include <QMainWindow>

#include "core/Types.h"

class BoardWidget;
class GameController;
class QAction;

// 中国象棋程序的主窗口：组织菜单、工具栏、棋盘和状态栏，并把操作转发给 GameController。
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onNewGame();
    void onUndo();
    void onResign();
    void onSaveGame();
    void onLoadGame();
    void onShowStats();
    void onGameFinished(GameStatus status, EndReason reason);
    void onStatsError(const QString& message);
    void refreshUi();

private:
    void createActions();
    QString buildStatusText() const;

    GameController* controller_ = nullptr;
    BoardWidget* boardWidget_ = nullptr;
    QAction* undoAction_ = nullptr;
    QAction* resignAction_ = nullptr;
};

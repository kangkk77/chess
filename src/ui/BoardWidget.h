// 负责人：成员 B（图形棋盘控件）
#pragma once

#include <vector>

#include <QPointF>
#include <QWidget>

#include "core/Types.h"

class ChessGame;
class QPainter;

// 棋盘控件：只负责把 ChessGame 的局面画出来，并把用户的合法点选转成 moveRequested 信号。
class BoardWidget : public QWidget {
    Q_OBJECT

public:
    explicit BoardWidget(QWidget* parent = nullptr);

    void setGame(const ChessGame* game);
    void setFlipped(bool flipped);
    void setInputEnabled(bool enabled);
    void clearSelection();

signals:
    void moveRequested(const Move& move);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    void updateLayout();
    QPointF boardToScreen(Position pos) const;
    Position screenToBoard(const QPointF& point) const;

    void drawBoardLines(QPainter& painter) const;
    void drawLastMove(QPainter& painter) const;
    void drawSelectionAndTargets(QPainter& painter) const;
    void drawCheckWarning(QPainter& painter) const;
    void drawPieces(QPainter& painter) const;

    const ChessGame* game_ = nullptr;    // 只读关联，不管理 ChessGame 生命周期
    bool flipped_ = false;
    bool inputEnabled_ = true;
    Position selected_;
    std::vector<Position> legalTargets_;

    double cellSize_ = 56.0;
    QPointF origin_;                     // 棋盘左上角交叉点 (0, 0) 的屏幕坐标
};

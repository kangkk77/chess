// 负责人：成员 B（图形棋盘控件）
#include "BoardWidget.h"

#include <algorithm>
#include <cmath>

#include <QColor>
#include <QFont>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>
#include <QRectF>
#include <QString>

#include "core/Board.h"
#include "core/ChessGame.h"
#include "core/Piece.h"

BoardWidget::BoardWidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(460, 520);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void BoardWidget::setGame(const ChessGame* game) {
    game_ = game;
    clearSelection();
}

void BoardWidget::setFlipped(bool flipped) {
    if (flipped_ == flipped) {
        return;
    }
    flipped_ = flipped;
    update();
}

void BoardWidget::setInputEnabled(bool enabled) {
    inputEnabled_ = enabled;
    if (!enabled) {
        clearSelection();
    }
}

void BoardWidget::clearSelection() {
    selected_ = Position{};
    legalTargets_.clear();
    update();
}

void BoardWidget::paintEvent(QPaintEvent* /*event*/) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);

    painter.fillRect(rect(), QColor(238, 224, 198));
    if (game_ == nullptr) {
        return;
    }

    drawBoardLines(painter);
    drawLastMove(painter);
    drawCheckWarning(painter);
    drawSelectionAndTargets(painter);
    drawPieces(painter);
}

void BoardWidget::mousePressEvent(QMouseEvent* event) {
    if (game_ == nullptr || !inputEnabled_ || event->button() != Qt::LeftButton) {
        return;
    }
    const Position clicked = screenToBoard(event->position());
    if (!clicked.isValid()) {
        clearSelection();
        return;
    }

    if (selected_.isValid()) {
        const auto it = std::find(legalTargets_.begin(), legalTargets_.end(), clicked);
        if (it != legalTargets_.end()) {
            const Move move(selected_, clicked);
            clearSelection();
            emit moveRequested(move);
            return;
        }
    }

    const Piece* piece = game_->board().pieceAt(clicked);
    if (piece != nullptr && piece->side() == game_->sideToMove()) {
        selected_ = clicked;
        legalTargets_.clear();
        const std::vector<Move> moves = game_->legalMovesFrom(clicked);
        for (const Move& move : moves) {
            legalTargets_.emplace_back(move.to);
        }
        update();
    } else {
        clearSelection();
    }
}

void BoardWidget::resizeEvent(QResizeEvent* /*event*/) {
    updateLayout();
}

void BoardWidget::updateLayout() {
    const double marginRatio = 0.85;
    const double cellW = width() / (BOARD_COLS - 1 + 2 * marginRatio);
    const double cellH = height() / (BOARD_ROWS - 1 + 2 * marginRatio);
    cellSize_ = std::max(28.0, std::min(cellW, cellH));

    const double boardW = cellSize_ * (BOARD_COLS - 1);
    const double boardH = cellSize_ * (BOARD_ROWS - 1);
    origin_ = QPointF((width() - boardW) / 2.0, (height() - boardH) / 2.0);
}

QPointF BoardWidget::boardToScreen(Position pos) const {
    const int drawRow = flipped_ ? (BOARD_ROWS - 1 - pos.row) : pos.row;
    const int drawCol = flipped_ ? (BOARD_COLS - 1 - pos.col) : pos.col;
    return QPointF(origin_.x() + drawCol * cellSize_,
                   origin_.y() + drawRow * cellSize_);
}

Position BoardWidget::screenToBoard(const QPointF& point) const {
    const int drawCol = static_cast<int>(std::llround((point.x() - origin_.x()) / cellSize_));
    const int drawRow = static_cast<int>(std::llround((point.y() - origin_.y()) / cellSize_));
    if (drawRow < 0 || drawRow >= BOARD_ROWS || drawCol < 0 || drawCol >= BOARD_COLS) {
        return Position{};
    }
    const QPointF center(origin_.x() + drawCol * cellSize_,
                         origin_.y() + drawRow * cellSize_);
    const double dx = point.x() - center.x();
    const double dy = point.y() - center.y();
    if (dx * dx + dy * dy > (cellSize_ * 0.48) * (cellSize_ * 0.48)) {
        return Position{};
    }
    const int row = flipped_ ? (BOARD_ROWS - 1 - drawRow) : drawRow;
    const int col = flipped_ ? (BOARD_COLS - 1 - drawCol) : drawCol;
    return Position{row, col};
}

void BoardWidget::drawBoardLines(QPainter& painter) const {
    const double boardW = cellSize_ * (BOARD_COLS - 1);
    const double boardH = cellSize_ * (BOARD_ROWS - 1);
    const double pad = cellSize_ * 0.62;

    // 棋盘底板
    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(229, 198, 146));
    painter.drawRoundedRect(
        QRectF(origin_.x() - pad, origin_.y() - pad, boardW + 2 * pad, boardH + 2 * pad),
        8, 8);

    const QColor lineColor(92, 58, 30);
    // 外粗框
    const double frame = cellSize_ * 0.1;
    painter.setPen(QPen(lineColor, 2.5));
    painter.setBrush(Qt::NoBrush);
    painter.drawRect(
        QRectF(origin_.x() - frame, origin_.y() - frame, boardW + 2 * frame, boardH + 2 * frame));

    painter.setPen(QPen(lineColor, 1.3));
    // 10 条横线
    for (int r = 0; r < BOARD_ROWS; ++r) {
        const double y = origin_.y() + r * cellSize_;
        painter.drawLine(QPointF(origin_.x(), y), QPointF(origin_.x() + boardW, y));
    }
    // 9 条竖线：左右两条贯通，中间 7 条在河界断开
    for (int c = 0; c < BOARD_COLS; ++c) {
        const double x = origin_.x() + c * cellSize_;
        if (c == 0 || c == BOARD_COLS - 1) {
            painter.drawLine(QPointF(x, origin_.y()), QPointF(x, origin_.y() + boardH));
        } else {
            painter.drawLine(QPointF(x, origin_.y()),
                             QPointF(x, origin_.y() + 4 * cellSize_));
            painter.drawLine(QPointF(x, origin_.y() + 5 * cellSize_),
                             QPointF(x, origin_.y() + boardH));
        }
    }

    // 九宫斜线
    auto drawCross = [&](int topRow) {
        painter.drawLine(QPointF(origin_.x() + 3 * cellSize_, origin_.y() + topRow * cellSize_),
                         QPointF(origin_.x() + 5 * cellSize_,
                                 origin_.y() + (topRow + 2) * cellSize_));
        painter.drawLine(QPointF(origin_.x() + 5 * cellSize_, origin_.y() + topRow * cellSize_),
                         QPointF(origin_.x() + 3 * cellSize_,
                                 origin_.y() + (topRow + 2) * cellSize_));
    };
    drawCross(0);
    drawCross(7);

    // 河界文字
    QFont riverFont = painter.font();
    riverFont.setPointSizeF(cellSize_ * 0.42);
    riverFont.setBold(true);
    painter.setFont(riverFont);
    painter.setPen(lineColor);
    const QRectF leftRiver(origin_.x() + 0.5 * cellSize_, origin_.y() + 4 * cellSize_,
                           3.0 * cellSize_, cellSize_);
    const QRectF rightRiver(origin_.x() + 4.5 * cellSize_, origin_.y() + 4 * cellSize_,
                            3.0 * cellSize_, cellSize_);
    painter.drawText(leftRiver, Qt::AlignCenter,
                     flipped_ ? QStringLiteral("汉  界") : QStringLiteral("楚  河"));
    painter.drawText(rightRiver, Qt::AlignCenter,
                     flipped_ ? QStringLiteral("楚  河") : QStringLiteral("汉  界"));
}

void BoardWidget::drawLastMove(QPainter& painter) const {
    const auto& history = game_->history();
    if (history.empty()) {
        return;
    }
    const Move& last = history.back().move;
    const double r = cellSize_ * 0.46;
    painter.setPen(QPen(QColor(46, 125, 209), 2.5));
    painter.setBrush(Qt::NoBrush);
    for (const Position& pos : {last.from, last.to}) {
        const QPointF p = boardToScreen(pos);
        painter.drawRoundedRect(QRectF(p.x() - r, p.y() - r, 2 * r, 2 * r), 6, 6);
    }
}

void BoardWidget::drawCheckWarning(QPainter& painter) const {
    if (!game_->isInCheck()) {
        return;
    }
    const Position generalPos = game_->board().findGeneral(game_->sideToMove());
    if (!generalPos.isValid()) {
        return;
    }
    const QPointF p = boardToScreen(generalPos);
    painter.setPen(QPen(QColor(214, 48, 49), 3.5));
    painter.setBrush(QColor(214, 48, 49, 45));
    const double r = cellSize_ * 0.48;
    painter.drawEllipse(p, r, r);
}

void BoardWidget::drawSelectionAndTargets(QPainter& painter) const {
    if (selected_.isValid()) {
        const QPointF p = boardToScreen(selected_);
        painter.setPen(QPen(QColor(21, 132, 103), 3.0));
        painter.setBrush(QColor(21, 132, 103, 35));
        const double r = cellSize_ * 0.47;
        painter.drawEllipse(p, r, r);
    }

    for (const Position& target : legalTargets_) {
        const QPointF p = boardToScreen(target);
        if (game_->board().isEmpty(target)) {
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(21, 132, 103, 185));
            painter.drawEllipse(p, cellSize_ * 0.14, cellSize_ * 0.14);
        } else {
            painter.setPen(QPen(QColor(214, 48, 49, 210), 3.0));
            painter.setBrush(Qt::NoBrush);
            painter.drawEllipse(p, cellSize_ * 0.44, cellSize_ * 0.44);
        }
    }
}

void BoardWidget::drawPieces(QPainter& painter) const {
    const double radius = cellSize_ * 0.42;
    QFont pieceFont = painter.font();
    pieceFont.setPointSizeF(cellSize_ * 0.42);
    pieceFont.setBold(true);
    painter.setFont(pieceFont);

    for (int r = 0; r < BOARD_ROWS; ++r) {
        for (int c = 0; c < BOARD_COLS; ++c) {
            const Position pos{r, c};
            const Piece* piece = game_->board().pieceAt(pos);
            if (piece == nullptr) {
                continue;
            }
            const QPointF center = boardToScreen(pos);
            const QColor ink = piece->side() == Side::Red
                                   ? QColor(178, 34, 34)
                                   : QColor(34, 34, 34);

            // 棋子阴影
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(0, 0, 0, 55));
            painter.drawEllipse(center + QPointF(2, 3), radius, radius);

            // 棋子底盘
            painter.setPen(QPen(QColor(120, 86, 48), 1.6));
            painter.setBrush(QColor(250, 236, 206));
            painter.drawEllipse(center, radius, radius);

            // 内圈
            painter.setPen(QPen(ink, 1.4));
            painter.setBrush(Qt::NoBrush);
            painter.drawEllipse(center, radius * 0.83, radius * 0.83);

            // 汉字
            painter.setPen(ink);
            painter.drawText(QRectF(center.x() - radius, center.y() - radius,
                                    2 * radius, 2 * radius),
                             Qt::AlignCenter,
                             QString::fromStdString(piece->name()));
        }
    }
}

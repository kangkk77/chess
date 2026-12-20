// 负责人：成员 B（战绩统计对话框）
#include "StatsDialog.h"

#include <QAbstractItemView>
#include <QDialogButtonBox>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QStringList>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVBoxLayout>

#include "app/StatsRepository.h"

StatsDialog::StatsDialog(const StatsRepository& stats, QWidget* parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("战绩统计"));
    resize(480, 260);

    const QStringList modes = {
        QStringLiteral("双人"),
        QStringLiteral("人机-简单"),
        QStringLiteral("人机-普通")
    };

    auto* table = new QTableWidget(modes.size(), 5, this);
    table->setHorizontalHeaderLabels({
        QStringLiteral("模式"),
        QStringLiteral("胜（红/玩家）"),
        QStringLiteral("负（黑/电脑）"),
        QStringLiteral("总局数"),
        QStringLiteral("胜率")
    });
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->verticalHeader()->setVisible(false);

    for (int row = 0; row < modes.size(); ++row) {
        const QString& modeKey = modes[row];
        const ModeStats st = stats.statsFor(modeKey);
        const QStringList cells = {
            modeKey,
            QString::number(st.wins),
            QString::number(st.losses),
            QString::number(st.total()),
            QString::number(st.winRate(), 'f', 1) + QStringLiteral("%")
        };
        for (int col = 0; col < cells.size(); ++col) {
            auto* item = new QTableWidgetItem(cells[col]);
            item->setTextAlignment(Qt::AlignCenter);
            table->setItem(row, col, item);
        }
    }

    auto* note = new QLabel(
        QStringLiteral("说明：双人模式按红方视角统计胜负；人机模式按玩家视角统计胜负。"),
        this);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
    buttons->button(QDialogButtonBox::Close)->setText(QStringLiteral("关闭"));

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(table);
    layout->addWidget(note);
    layout->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

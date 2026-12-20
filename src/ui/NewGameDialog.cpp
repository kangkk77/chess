// 负责人：成员 B（新对局设置对话框）
#include "NewGameDialog.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QVBoxLayout>

NewGameDialog::NewGameDialog(const GameConfig& initial, QWidget* parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("新对局"));

    pvpRadio_ = new QRadioButton(QStringLiteral("本地双人"), this);
    aiRadio_ = new QRadioButton(QStringLiteral("人机对战"), this);
    if (initial.mode == GameMode::HumanVsAI) {
        aiRadio_->setChecked(true);
    } else {
        pvpRadio_->setChecked(true);
    }

    auto* modeLayout = new QHBoxLayout();
    modeLayout->addWidget(pvpRadio_);
    modeLayout->addWidget(aiRadio_);

    sideCombo_ = new QComboBox(this);
    sideCombo_->addItem(QStringLiteral("执红（先手）"));
    sideCombo_->addItem(QStringLiteral("执黑（后手，棋盘翻转）"));
    sideCombo_->setCurrentIndex(initial.humanSide == Side::Black ? 1 : 0);

    difficultyCombo_ = new QComboBox(this);
    difficultyCombo_->addItem(QStringLiteral("简单（随机走）"));
    difficultyCombo_->addItem(QStringLiteral("普通（贪心吃子）"));
    difficultyCombo_->setCurrentIndex(initial.difficulty == Difficulty::Normal ? 1 : 0);

    redNameEdit_ = new QLineEdit(
        initial.redName.startsWith(QStringLiteral("电脑")) ? QStringLiteral("红方")
                                                           : initial.redName,
        this);
    blackNameEdit_ = new QLineEdit(
        initial.blackName.startsWith(QStringLiteral("电脑")) ? QStringLiteral("黑方")
                                                             : initial.blackName,
        this);

    auto* form = new QFormLayout();
    form->addRow(QStringLiteral("对局模式："), modeLayout);
    form->addRow(QStringLiteral("我方执子："), sideCombo_);
    form->addRow(QStringLiteral("电脑难度："), difficultyCombo_);
    form->addRow(QStringLiteral("红方姓名："), redNameEdit_);
    form->addRow(QStringLiteral("黑方姓名："), blackNameEdit_);

    auto* buttons =
        new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setText(QStringLiteral("开始"));
    buttons->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));

    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(form);
    mainLayout->addWidget(buttons);

    connect(pvpRadio_, &QRadioButton::toggled, this, &NewGameDialog::updateModeWidgets);
    connect(sideCombo_, &QComboBox::currentIndexChanged, this, &NewGameDialog::updateModeWidgets);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    updateModeWidgets();
}

GameConfig NewGameDialog::config() const {
    GameConfig cfg;
    cfg.mode = aiRadio_->isChecked() ? GameMode::HumanVsAI : GameMode::LocalPvP;
    cfg.humanSide = sideCombo_->currentIndex() == 1 ? Side::Black : Side::Red;
    cfg.difficulty = difficultyCombo_->currentIndex() == 1 ? Difficulty::Normal : Difficulty::Easy;
    cfg.redName = redNameEdit_->text().trimmed().isEmpty()
                      ? QStringLiteral("红方")
                      : redNameEdit_->text().trimmed();
    cfg.blackName = blackNameEdit_->text().trimmed().isEmpty()
                        ? QStringLiteral("黑方")
                        : blackNameEdit_->text().trimmed();
    return cfg;
}

void NewGameDialog::updateModeWidgets() {
    const bool isAi = aiRadio_->isChecked();
    sideCombo_->setEnabled(isAi);
    difficultyCombo_->setEnabled(isAi);

    const bool humanIsRed = sideCombo_->currentIndex() == 0;
    redNameEdit_->setEnabled(!isAi || humanIsRed);
    blackNameEdit_->setEnabled(!isAi || !humanIsRed);
}

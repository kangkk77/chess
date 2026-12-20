// 负责人：成员 B（新对局设置对话框）
#pragma once

#include <QDialog>

#include "app/GameConfig.h"

class QComboBox;
class QLineEdit;
class QRadioButton;

// 新对局对话框：选择本地双人或人机对战、难度、执红/执黑和玩家姓名。
class NewGameDialog : public QDialog {
    Q_OBJECT

public:
    explicit NewGameDialog(const GameConfig& initial, QWidget* parent = nullptr);

    GameConfig config() const;

private slots:
    void updateModeWidgets();

private:
    QRadioButton* pvpRadio_ = nullptr;
    QRadioButton* aiRadio_ = nullptr;
    QComboBox* sideCombo_ = nullptr;
    QComboBox* difficultyCombo_ = nullptr;
    QLineEdit* redNameEdit_ = nullptr;
    QLineEdit* blackNameEdit_ = nullptr;
};

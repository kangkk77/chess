// 负责人：成员 B（战绩统计对话框）
#pragma once

#include <QDialog>

class StatsRepository;

// 战绩对话框：按模式表格展示胜、负、总局数和胜率。
class StatsDialog : public QDialog {
    Q_OBJECT

public:
    explicit StatsDialog(const StatsRepository& stats, QWidget* parent = nullptr);
};

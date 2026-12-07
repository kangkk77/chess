//负责人：成员B的主窗口
#pragma once
#include <QMainWindow>

//中国象棋程序的主窗口
class MainWindow: public QMainWindow {
    public:
        // 创建窗口并设置初始标题和大小。
        explicit MainWindow(QWidget* parent = nullptr);
};

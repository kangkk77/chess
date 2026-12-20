# 成员 B 的 AI 使用记录

- 姓名：（待填）
- 负责模块：`src/app/`、`src/ui/`、`src/main.cpp`、`resources/`、`tests/app/`

记录规则见 [AGENTS.md](../../AGENTS.md) 第 6 节。AI 每次帮完忙会在本文件末尾追加一条，“使用者自己完成或修改的部分”由本人填写。期末写报告“附2 AI使用报告”时按本文件整理。

## 2026-12-11 梳理成员 B 任务路线并辅助完成玩家模块（`Player` 与 `LocalPlayer`）

- 工具：Google Antigravity
- 让 AI 做了什么：
  - 阅读整个仓库、考核要求及 Git 分支状态，按“B 不等 A”的并行策略为成员 B 制定分步开发计划，指导从最新 `main` 创建 `member-b-player` 分支。
  - 按使用者要求，AI 不直接修改工作区源码，给出 `src/app/Player.h` 与 `src/app/Player.cpp` 的参考代码由使用者自己手敲录入。
  - 检查使用者手敲的 `src/app/Player.h`，定位 4 处编译错误和 1 处项目注释规范遗漏，交由使用者自行修改。
- AI 改动的文件：无（代码由使用者自己手敲录入与修改）
- 解决了什么问题：
  - 明确了成员 B 的任务推进顺序与 `Player` 抽象基类接口。
  - 定位 `src/app/Player.h` 中的问题：类名 `player` 与析构函数 `~Player` 大小写不一致（应统一为大驼峰 `Player`）；纯虚函数 `cancelTurn()` 误拼为 `cancalTurn()`；成员变量类型 `QString` 误拼为 `Qstring`；类定义末尾右大括号 `}` 后缺少分号 `};`；文件首行缺少 `AGENTS.md` 要求的负责人注释。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-20 给出 `Player.cpp` 和 `LocalPlayer` 参考代码并检查 `Player.h`

- 工具：Google Antigravity（Gemini Helium）
- 让 AI 做了什么：
  - 检查 `member-b-player` 分支状态及恢复出来的 `src/app/Player.h`，确认已与最新 `main`（`7e71d72`）同步。
  - 按使用者“自己手敲录入”的要求，给出 `src/app/Player.cpp`、`src/app/LocalPlayer.h`、`src/app/LocalPlayer.cpp` 的参考代码，并讲解 `Player` / `LocalPlayer` 的职责分工、信号槽与虚函数多态。
  - 汇报项目整体进度并顺手检查使用者刚录入的 `src/app/Player.cpp`，指出 2 处编译错误（`Qstring` 大小写、`QObject&` 应为 `QObject*`）和 1 处注释规范遗漏。
  - 按使用者“全都自己手敲”的要求，继续给出 `src/app/AIPlayer.h/.cpp`、`src/app/GameConfig.h/.cpp` 及 `CMakeLists.txt` 接入 `chess_app`（含 `CMAKE_AUTOMOC ON`）的参考代码与答辩要点。
  - 执行 `cmake --build` 编译验证，定位 `src/app/LocalPlayer.h/.cpp` 中的 3 处拼写/语法错误；确认 `Player.cpp`、`AIPlayer.cpp`、`GameConfig.cpp` 全部一次编译通过。
  - 给出 `src/app/StatsRepository.h/.cpp` 与 `tests/app/test_stats.cpp` 的参考代码及答辩要点。
  - 检查 `CMakeLists.txt` 构建错误及文件位置（确认 `LocalPlayer` 已修好、`StatsRepository.h/.cpp` 无误），并给出 `src/app/GameController.h/.cpp` 的参考代码与答辩要点。
  - 审查 `GameController.h/.cpp`（未发现语法错误），再次提示修复 `CMakeLists.txt` 第 92 行右括号与 `test_stats.cpp` 目录位置，并给出 `src/ui/BoardWidget.h/.cpp` 参考代码及答辩要点。
  - 检查 `BoardWidget` 构建状态（发现 `CMakeLists.txt` 第 96 行漏掉右括号 `)` 且 `test_stats.cpp` 仍未移至 `tests/app/`），并给出最后一批界面代码 `NewGameDialog`、`StatsDialog`、`MainWindow` 及最终 `CMakeLists.txt` 链接配置的参考代码。
  - 按使用者要求修改 `CMakeLists.txt` 中 `chess` 目标的源文件列表与 `chess_app` 链接配置；构建并运行 `chess_app` 与 `test_stats` 单元测试；顺手检查出 `StatsDialog.cpp` 误贴了 `MainWindow.cpp` 内容、`NewGameDialog.cpp` 缺 `#include <QPushButton>`。
  - 按使用者“完成所有后置工作”要求：将错位的 `MainWindow.cpp` 内容移回 `src/ui/MainWindow.cpp`（并补 `#include <QDialog>`），重写 `src/ui/StatsDialog.cpp`，给 `src/ui/NewGameDialog.cpp` 补 `#include <QPushButton>`；为成员 B 文件补齐首行负责人注释与末尾换行符；执行全量构建、全部 12 项 `ctest` 测试、无头启动冒烟测试及 `GameController` 端到端流程验证。
  - 根据使用者手工测试反馈（“红方走完第一步，黑方没法走、没有响应”），定位并修复 `src/app/GameController.cpp` 中 `emit stateChanged()` 与 `beginCurrentTurn()` 的调用顺序 bug，重新编译并验证全部测试与信号回调时的输入状态。
- AI 改动的文件：`CMakeLists.txt`（仅修改 `chess` 可执行目标那一段）、`src/ui/MainWindow.cpp`、`src/ui/StatsDialog.cpp`、`src/ui/NewGameDialog.cpp`、`src/app/Player.cpp`、`src/app/LocalPlayer.h`、`src/app/LocalPlayer.cpp`、`src/app/GameController.cpp`、`src/main.cpp`（以及为成员 B 的 19 个源文件补末尾换行符）；追加本条 AI 使用记录。
- 解决了什么问题：
  - 梳理了成员 B 当前剩余任务顺序，给出了玩家基类实现和本地真人玩家类设计（用 `active_` 标志控制是否接收棋盘输入），并提醒移出误暂存的 `src/app/chess.code-workspace`。
  - 提前定位了 `src/app/Player.cpp` 第 3 行的参数类型和拼写错误。
  - 确定了 `AIPlayer` 持有 `std::unique_ptr<AIStrategy>`（组合）和只读指针 `const ChessGame*`（关联），以及 `GameConfig` 的模式/难度枚举与字符串互转接口。
  - 定位 `LocalPlayer.h` 第 5 行多写冒号（`::` 应为 `:`）、第 19 行缺分号、`LocalPlayer.cpp` 第 1 行文件名拼错（`LocalPlyer.h`）。
  - 完成 `StatsRepository` 设计（`std::map` 按模式存储、JSON 文件读写、解析错误抛异常并在 `load()` 边界 `catch`）。
  - 定位 `CMakeLists.txt` 第 92 行提前闭合右括号，以及 `test_stats.cpp` 误放在 `src/app/` 而非 `tests/app/`。
  - 完成 `GameController` 设计（组合拥有 `ChessGame`、两个 `Player` 和 `StatsRepository`，处理轮流走子、悔棋、认输、存档读档和战绩记录）。
  - 完成 `BoardWidget` 设计（重写 `paintEvent`、`mousePressEvent`、`resizeEvent`，绘制棋盘、棋子、可走点高亮、上一步标记、将军提示与执黑翻转）。
  - 完成 `NewGameDialog`、`StatsDialog`、`MainWindow` 设计（严格只含必做功能：新对局、悔棋、认输、存档读档、战绩查看、将军与胜负提示，战绩存放在 `QStandardPaths::AppDataLocation`）。
  - 完成 `CMakeLists.txt` 中 `chess` 目标更新；修复 `StatsDialog.cpp` / `MainWindow.cpp` 错位和 `NewGameDialog.cpp` 缺头文件后，全量编译通过、12/12 单元测试全部通过、程序无头启动与 `GameController` 端到端流程（双人、人机简单/普通、执黑翻转、悔棋、认输、战绩写入、存档读档及损坏文件拦截）全部验证通过。
  - 修复 `GameController.cpp` 在 `startNewGame()`、`undo()`、`loadGame()`、`onMoveChosen()` 中先 `emit stateChanged()` 后 `beginCurrentTurn()` 导致的黑方棋盘锁死 bug（刷新 UI 时 `LocalPlayer::active_` 尚未置为 `true`，导致 `BoardWidget::inputEnabled_` 被错误设为 `false`）。
- 使用者自己完成或修改的部分：（由使用者填写）

# 中国象棋对战系统 项目规划

最后更新：2026-12-03。分工、接口、类清单有变动时同步更新本文件。

## 1. 目标和评分对照

课设要求（见 [requirement/](../requirement/)）和本项目的对应关系：

| 评分项 | 分值 | 本项目怎么拿 |
|---|---|---|
| 基本要求：封装、派生类、多文件、文件操作、代码量 | 60 | 两人各有一套继承体系，各有一处文件读写，见第 6 节 |
| 系统完善：多态、STL、界面美化、图形界面 | 40 | 棋子、AI、玩家三处多态；Qt 图形界面；STL 贯穿规则和 AI |
| 报告：每人写自己负责的部分 | 报告分 | 两人的模块边界清楚，各自都有足够的类设计和算法可写 |

关键日期：

- **2026-12-30 22:00**：源码（组长交，文件夹名“第x组中国象棋系统源码”，只打包 `.h` / `.cpp` 和资源）和每人的报告交给学委。
- 系统演示评分日期以老师通知为准。如果早于 12-30，第 9 节的时间线整体提前。

## 2. 功能清单

**P0 必做**（第一次集成前完成）；**P1 应做**（第二次集成前完成）；**P2 有余力再做**（功能冻结前没开始就放弃）。

| 优先级 | 功能 | 说明 | 负责 |
|---|---|---|---|
| P0 | 中国象棋规则 | 7 种棋子走法、将帅照面、不能送将、将死和困毙判负，见第 3 节 | A |
| P0 | 图形棋盘 | 画棋盘和棋子，点选走子，高亮可走位置，标出上一步，将军时提示 | B |
| P0 | 本地双人对战 | 同一台电脑轮流走棋 | B |
| P0 | 人机对战 | 至少一档能正常下棋的 AI，人可以选执红或执黑 | A 算法，B 接入 |
| P0 | 悔棋 | 双人模式退一步，人机模式退到人走之前 | A 撤销，B 规则 |
| P0 | 存档和读档 | 棋谱写成文本文件，读回后能接着下 | A 格式，B 界面 |
| P1 | AI 三档难度 | 简单、中等、困难，困难档有思考时间上限 | A |
| P1 | 中文记谱和着法列表 | 生成“炮二平五”“马8进7”这样的记谱，界面侧栏显示 | A 记谱，B 显示 |
| P1 | 复盘 | 打开棋谱，前进、后退、跳到任意一步 | A 数据，B 界面 |
| P1 | 认输和求和 | 认输直接结束；人机模式下求和由 AI 根据局面评分决定接不接受 | A 判定，B 界面 |
| P1 | 和棋规则 | 60 回合无吃子判和，同一局面出现 3 次判和 | A |
| P1 | 提示一步 | 用困难档 AI 算一步推荐走法，在棋盘上标出来 | B（调用 A 的 AI） |
| P1 | 战绩统计 | 按模式和难度记录胜负，保存到文件，界面查看胜率 | B |
| P1 | 设置 | 玩家名、默认难度、是否显示可走位置、棋盘翻转等，保存到文件 | B |
| P2 | 局域网联机 | 一方建房，一方输入 IP 加入；同一台电脑开两个窗口即可演示 | B |
| P2 | 计时 | 局时或步时，超时判负 | B 计时，A 判定 |
| P2 | 残局和摆棋 | 从 FEN 局面开局，内置几个经典残局 | A 解析，B 界面 |
| P2 | 局面评分曲线 | 每步后的局面评分画成折线，复盘时看哪步走坏了 | A 估值，B 绘图 |
| P2 | 长将判负 | 正式规则中长将一方判负 | A |
| P2 | 音效 | 落子、吃子、将军的声音；需要额外装 Qt Multimedia 模块 | B |

## 3. 规则范围

棋盘坐标约定：行号 0 到 9，第 0 行是黑方底线，第 9 行是红方底线，河界在第 4 行和第 5 行之间；列号 0 到 8，从红方看从左到右。红方先走。

走法：

| 棋子 | 规则 |
|---|---|
| 帅 / 将 | 只能在九宫内，横或竖走一格 |
| 仕 / 士 | 只能在九宫内，斜走一格 |
| 相 / 象 | 斜走两格（田字）；田字中心有子不能走（塞象眼）；不能过河 |
| 马 | 走日字；朝走的方向紧挨着有子不能走（蹩马腿） |
| 车 | 横竖走任意格，不能越过棋子 |
| 炮 | 不吃子时和车一样；吃子时中间必须正好隔一个子（炮架） |
| 兵 / 卒 | 过河前只能向前一格；过河后可以向前或左右走一格；永远不能后退 |

全局规则：

1. 帅和将不能在同一列上直接相对，中间至少要有一个子（将帅照面）。
2. 走完后自己的帅/将被攻击或形成照面的走法不合法（不能送将）。
3. 胜负：被将死判负；轮到一方走但没有任何合法走法（困毙）也判负，这一点和国际象棋不同；认输判负；有计时时超时判负。
4. 和棋：双方同意；连续 60 回合（120 步）双方都没有吃子；同一局面（且轮到同一方走）出现 3 次。
5. 正式比赛规则里还有长将、长捉等复杂判罚。本项目只把“长将判负”列为 P2，其他不做，并在报告里说明这是简化处理。

写报告前把和棋步数等细节和《中国象棋竞赛规则》原文核对一遍，在参考文献里注明。

## 4. 总体架构

分四层，依赖只能从上往下：

```
┌──────────────────────────────────────────────┐
│ ui  界面（成员 B）                              │  Qt Widgets
│ MainWindow  BoardWidget  各种对话框  ReplayWindow │
├──────────────────────────────────────────────┤
│ app 对局控制（成员 B）       net 联机（B，可选）   │  Qt Core / Network
│ GameController  Player 体系  战绩  设置          │
├──────────────────────────────────────────────┤
│ record 棋谱（成员 A）                            │  Qt Core（只用 QFile）
│ ai 人机算法（成员 A）                            │  纯标准库
├──────────────────────────────────────────────┤
│ core 规则引擎（成员 A）                          │  纯标准库
│ Types  Piece 体系  Board  ChessGame  Notation    │
└──────────────────────────────────────────────┘
```

这样分的好处：

- **A 不需要等界面**：core 和 ai 是纯 C++，A 用命令行测试程序就能验证规则和 AI。
- **B 不需要懂规则**：界面只问 `ChessGame` 要“这个子能走哪些格”“这步合不合法”“谁赢了”，规则全部封装在 core 里。
- 这也正好是报告里“总体设计”一节的模块图。

一步棋的流程（人机模式，人执红）：

1. 用户在 `BoardWidget` 上点了一个红子，`BoardWidget` 调用 `game.legalMovesFrom(pos)` 拿到可走位置并高亮。
2. 用户点目标格，`BoardWidget` 发出 `moveRequested(move)` 信号，`LocalPlayer` 收到后发出 `moveChosen(move)`。
3. `GameController` 调用 `game.makeMove(move)`，成功后通知界面刷新，再让黑方的 `AIPlayer` 开始思考。
4. `AIPlayer` 把 `ChessGame` 拷贝一份交给后台线程，调用 `strategy->chooseMove(copy)`；算完后发出 `moveChosen(move)`。
5. `GameController` 走这步棋。如果 `game.status()` 不再是对局中，就结束对局、写战绩。

## 5. 公共接口（第一周两人一起定下来）

下面是头文件的草案，第一周两人一起把它们写成真正的头文件（只有声明和注释，没有实现）并合入 `main`。之后 A 负责实现，B 只调用。改动按 [AGENTS.md](../AGENTS.md) 第 3 节的流程走。

### 5.1 `src/core/Types.h`

```cpp
constexpr int BOARD_ROWS = 10;
constexpr int BOARD_COLS = 9;

enum class Side { Red, Black };
Side opposite(Side side);

// 帅(将) 仕(士) 相(象) 马 车 炮 兵(卒)
enum class PieceType { General, Advisor, Elephant, Horse, Chariot, Cannon, Soldier };

struct Offset {                                 // 方向或位移，如 {-1, 0} 表示红方向前一步
    int dRow = 0;
    int dCol = 0;
};

struct Position {
    int row = -1;
    int col = -1;
    bool isValid() const;                       // 是否在棋盘内
    bool operator==(const Position& other) const;
    bool operator!=(const Position& other) const;
};
Position operator+(const Position& pos, const Offset& offset);   // 走法生成里写 from + step

struct Move {
    Position from;
    Position to;
    Move() = default;
    Move(Position from, Position to);           // 有构造函数才能 moves.emplace_back(from, to)
    bool operator==(const Move& other) const;
};
std::ostream& operator<<(std::ostream& os, const Move& move);    // 输出 ICCS 坐标如 h2e2，测试用

enum class GameStatus { Playing, RedWin, BlackWin, Draw };
enum class EndReason { None, Checkmate, Stalemate, Resign, Timeout,
                       DrawAgreed, MoveLimit, Repetition, PerpetualCheck };
```

### 5.2 `src/core/Piece.h`

```cpp
class Board;

// 棋子抽象基类：每种棋子自己知道怎么走
class Piece {
public:
    explicit Piece(Side side);
    virtual ~Piece() = default;

    Side side() const;
    virtual PieceType type() const = 0;
    virtual std::string name() const = 0;       // 红黑用字不同，如“帅”和“将”
    virtual int value() const = 0;              // 子力价值，AI 估值用
    // 按本棋子的走法规则生成落点（含吃子），不检查走完后是否送将
    virtual std::vector<Position> candidateMoves(const Board& board, Position from) const = 0;
    virtual std::unique_ptr<Piece> clone() const = 0;   // 拷贝棋盘时用

    static int liveCount();                     // 当前存活的棋子对象数，测试检查内存泄漏用

private:
    Side side_;
    static int liveCount_;                      // 构造时加一、析构时减一，在 Piece.cpp 里定义
};

// 派生类：General、Advisor、Elephant、Horse、Chariot、Cannon、Soldier，各一对文件

class PieceFactory {
public:
    static std::unique_ptr<Piece> create(PieceType type, Side side);
    static std::unique_ptr<Piece> fromFenChar(char c);   // 'R' 红车，'r' 黑车，不认识返回空
};
```

### 5.3 `src/core/Board.h`

```cpp
// 棋盘：只负责存放棋子和回答“某格有什么、某格是否被攻击”，不管轮到谁走
class Board {
public:
    Board();                                    // 空棋盘
    static Board standard();                    // 标准开局

    // 棋子用 unique_ptr 管理，编译器不会生成拷贝构造，五个特殊成员函数都要明确写出
    Board(const Board& other);                  // 深拷贝：逐个调用 clone()
    Board& operator=(const Board& other);
    Board(Board&& other) noexcept;              // 移动：直接接管棋子，不复制
    Board& operator=(Board&& other) noexcept;
    ~Board();

    const Piece* pieceAt(Position pos) const;   // 空位或越界返回 nullptr
    bool isEmpty(Position pos) const;
    void placePiece(Position pos, std::unique_ptr<Piece> piece);
    std::unique_ptr<Piece> takePiece(Position pos);
    std::unique_ptr<Piece> movePiece(const Move& move);   // 返回被吃的子，没吃子返回空

    Position findGeneral(Side side) const;
    bool isAttackedBy(Position pos, Side attacker) const;
    bool isInCheck(Side side) const;            // 被攻击或将帅照面都算

    std::string toFen() const;                  // 只含棋子摆放部分
    static Board fromFen(const std::string& fen);   // 格式错误抛出 std::invalid_argument
};

// 不需要保存状态的规则工具函数放在命名空间里（src/core/Rules.h）
namespace rules {
bool inPalace(Position pos, Side side);         // 是否在 side 一方的九宫内
bool hasCrossedRiver(Position pos, Side side);  // side 一方的棋子在 pos 是否已过河
}
```

### 5.4 `src/core/ChessGame.h`

```cpp
// 一步棋的完整记录，界面的着法列表和棋谱都用它
struct MoveRecord {
    Move move;
    PieceType moved;
    std::optional<PieceType> captured;
    std::string notation;                       // 中文记谱，如“炮二平五”
    bool givesCheck = false;
};

// 一盘棋：棋盘 + 轮到谁走 + 历史 + 胜负。规则判定都在这里
class ChessGame {
public:
    static constexpr int MOVE_LIMIT_PLIES = 120;    // 60 回合无吃子判和

    ChessGame();                                // 标准开局，红方先走
    ChessGame(const Board& board, Side sideToMove);
    static ChessGame fromFen(const std::string& fen);   // 格式错误抛出 std::invalid_argument

    const Board& board() const;
    Side sideToMove() const;
    const std::vector<MoveRecord>& history() const;

    std::vector<Move> legalMoves() const;                    // 当前一方全部合法走法
    std::vector<Move> legalMovesFrom(Position from) const;   // 界面高亮用
    bool isLegal(const Move& move) const;
    bool makeMove(const Move& move);            // 不合法或已结束返回 false，局面不变
    bool undoMove();                            // 没有可撤销的返回 false

    bool isInCheck() const;                     // 当前一方是否正被将军
    GameStatus status() const;
    EndReason endReason() const;
    void resign(Side side);
    void agreeDraw();
    void timeout(Side side);

    std::string toFen() const;                  // 含轮到谁走
};
```

`ChessGame` 可以拷贝，AI 在副本上搜索，不影响界面正在显示的那一盘。

走法非法是正常情况（用户点错了），所以 `makeMove()` 返回 `false`，不抛异常；FEN 格式错误只会出现在读文件时，属于异常情况，所以抛异常，由读档函数统一接住。

### 5.5 `src/ai/AIStrategy.h`

```cpp
enum class Difficulty { Easy, Medium, Hard };

// AI 策略抽象基类
class AIStrategy {
public:
    virtual ~AIStrategy() = default;
    virtual std::string name() const = 0;       // 显示用，如“中等（α-β 搜索 3 层）”
    // 为当前轮到的一方选一步棋。同步计算，可能要几秒，调用方负责放到后台线程。
    // 对局已结束或没有合法走法时返回 std::nullopt
    virtual std::optional<Move> chooseMove(const ChessGame& game) = 0;
    void requestStop();                         // 让搜索尽快返回目前最好的结果（悔棋、关窗口时用）

protected:
    bool stopRequested() const;

private:
    std::atomic<bool> stop_{false};
};

class AIFactory {
public:
    static std::unique_ptr<AIStrategy> create(Difficulty level);
};

// 局面估值，评分曲线和求和判断也用。不同难度用不同的权重，所以是有状态的类
class Evaluator {
public:
    explicit Evaluator(bool usePositionTable = true);
    int evaluate(const Board& board, Side side) const;    // 正数表示 side 占优
};
```

### 5.6 `src/record/GameRecord.h`

```cpp
struct RecordInfo {
    std::string redName;
    std::string blackName;
    std::string mode;                           // “双人”“人机-中等”“联机”
    std::string date;
    std::string result;                         // “红胜”“黑胜”“和棋”“未结束”
};

// 棋谱：开局局面 + 着法序列，负责文件读写和复盘
class GameRecord {
public:
    static const std::string FORMAT_VERSION;    // 写进文件头，读档时检查

    GameRecord();
    GameRecord(const ChessGame& game, const RecordInfo& info);

    bool saveToFile(const QString& path, QString* error = nullptr) const;
    // 内部解析出错时抛异常，在这里 catch 后转成 error 里的提示信息，不让异常传到界面
    static std::optional<GameRecord> loadFromFile(const QString& path, QString* error = nullptr);

    const RecordInfo& info() const;
    int moveCount() const;
    ChessGame replayTo(int ply) const;          // 从开局走到第 ply 步，复盘用
    ChessGame toGame() const;                   // 走完全部着法，读档后接着下
};
```

棋谱文件格式建议（文本，人能直接看懂，A 可以调整）：

```
[Version "1"]
[Red "张三"]
[Black "电脑（中等）"]
[Mode "人机-中等"]
[Date "2026-12-08"]
[Result "红胜"]
[FEN "rnbakabnr/9/1c5c1/p1p1p1p1p/9/9/P1P1P1P1P/1C5C1/9/RNBAKABNR w"]
1. h2e2 炮二平五   h9g7 马8进7
2. ...
```

每步存 ICCS 坐标（如 `h2e2`）和中文记谱。读档时只解析坐标，中文记谱是给人看的。

## 6. 分工

一句话：**A 负责“棋”（规则、AI、棋谱），B 负责“下棋的人和界面”（玩家、对局流程、界面、战绩、联机）**。

A 适合喜欢算法、能耐心抠规则细节的人；B 适合喜欢做界面、愿意多和 Qt 打交道的人。A 的工作前紧后松（B 要用 core），B 的工作前松后紧（集成和收尾都在 B 那边）。

| | 成员 A | 成员 B |
|---|---|---|
| 姓名 | 待定 | 待定 |
| 目录 | `src/core/` `src/ai/` `src/record/` `tests/core/` | `src/app/` `src/ui/` `src/net/` `src/main.cpp` `resources/` |
| 预计有效代码 | 约 1300 到 1600 行 | 约 1400 到 1800 行（含联机） |

### 6.1 成员 A：规则引擎、AI、棋谱

| 类 | 职责 |
|---|---|
| `Piece`（抽象） | 棋子基类，纯虚函数 `candidateMoves`、`name`、`value`、`clone` |
| `General` `Advisor` `Elephant` `Horse` `Chariot` `Cannon` `Soldier` | 7 个派生类，各自实现走法 |
| `PieceFactory` | 按类型或 FEN 字符创建棋子 |
| `Board` | 10×9 格子，存棋子、判断攻击和将军、FEN 转换、深拷贝和移动 |
| `rules` 命名空间 | 九宫、过河等规则工具函数 |
| `ChessGame` | 合法走法过滤、走子和撤销、胜负和和棋判定、历史记录 |
| `notation` 命名空间 | 生成中文记谱（含“前炮”“后马”这类同列区分） |
| `AIStrategy`（抽象） | AI 策略基类 |
| `RandomStrategy` | 随机合法走法，开发初期给 B 联调用，也可以当“入门”档 |
| `GreedyStrategy` | 简单档：只看一步，优先吃最值钱的子，加一点随机 |
| `MinimaxStrategy` | 中等和困难档：α-β 剪枝，吃子优先的走法排序，迭代加深加时间上限 |
| `Evaluator` | 子力价值加位置分值表 |
| `AIFactory` | 按难度创建策略 |
| `GameRecord` | 棋谱文件读写、解析、复盘 |

报告里能写的面向对象内容：

- **抽象类和多态**：`Board` 和 `ChessGame` 通过 `Piece*` 统一调用 `candidateMoves()`，没有按棋子类型写的 `switch`；加一种棋子不用改棋盘代码。
- **深拷贝**：`Board` 持有 `unique_ptr<Piece>`，拷贝构造和赋值运算符里调用 `clone()`。可以讲深浅拷贝的区别、为什么要自己写拷贝构造（原型模式）。
- **策略模式**：三种 AI 都继承 `AIStrategy`，B 那边只认基类指针，换难度不改调用代码。
- **工厂**：`PieceFactory`、`AIFactory`。
- **运算符重载**：`Position`、`Move` 的 `==`。
- **STL**：`array`、`vector`、`optional`、`unordered_map`（统计重复局面）、`sort`（走法排序）、`atomic`（停止搜索）。
- **文件操作**：棋谱的写出、逐行解析、格式错误处理。
- **算法**：α-β 剪枝搜索、估值函数，报告里可以配流程图。

测试（`tests/core/`，命令行程序，`ctest` 运行）：

- 走法计数：从标准开局出发，1 步、2 步、3 步之内的所有走法序列数应为 44、1920、79666。这个数对了，说明走法生成基本没错。
- 单项规则：蹩马腿、塞象眼、炮架、兵过河、将帅照面、送将、困毙，各设计一个局面测。
- 内存：记下 `Piece::liveCount()`，然后拷贝棋盘、走子吃子、悔棋、销毁棋盘，最后检查计数回到原值。
- 棋谱：保存后再读回，局面和着法完全一致；读一个格式错误的文件，返回失败和提示，程序不崩溃。
- AI：给一个一步就能将死的局面，中等档必须找到这一步。

### 6.2 成员 B：对局流程、界面、战绩、联机

| 类 | 职责 |
|---|---|
| `Player`（抽象，继承 `QObject`） | 玩家基类：`startTurn()`、`cancelTurn()`、`acceptsBoardInput()`，信号 `moveChosen(Move)` |
| `LocalPlayer` | 本地真人，从棋盘点击得到走法 |
| `AIPlayer` | 电脑，持有 `AIStrategy`，用 `QtConcurrent` 在后台线程计算 |
| `NetworkPlayer`（P2） | 远端对手，走法来自网络 |
| `GameConfig` | 一局的设置：模式、人执哪方、难度、玩家名、计时；模式和难度与字符串互相转换（存文件用） |
| `GameController` | 持有 `ChessGame` 和两个 `Player`，调度轮流走棋，处理悔棋、认输、求和、存档、读档，对局结束时写战绩 |
| `StatsRepository` | 战绩的读写和统计（JSON 文件，`QFile` 加 `QJsonDocument`） |
| `Settings` | 设置的读写 |
| `MainWindow` | 主窗口：菜单、工具栏、着法列表、对局信息 |
| `BoardWidget` | 棋盘控件：重写 `paintEvent` 画棋盘棋子，重写 `mousePressEvent` 处理点击，支持翻转 |
| `NewGameDialog` `SettingsDialog` `StatsDialog` | 新对局、设置、战绩对话框 |
| `ReplayWindow` | 复盘窗口：打开棋谱，前进、后退、拖动到任意一步 |
| `NetSession`、`NetMessage` 体系（P2） | 联机：TCP 连接，消息类 `MoveMessage`、`UndoRequestMessage`、`ResignMessage` 等，按行收发文本 |

报告里能写的面向对象内容：

- **抽象类和多态**：`GameController` 只认 `Player*`。本地双人、人机、联机只是两个 `Player` 的组合不同，控制器代码完全一样。
- **继承框架类并重写虚函数**：`BoardWidget` 重写 `paintEvent`、`mousePressEvent`、`resizeEvent`；`MainWindow` 继承 `QMainWindow`；对话框继承 `QDialog`。
- **MVC 分层**：`ChessGame` 是模型，`BoardWidget` 是视图，`GameController` 是控制器。
- **观察者模式**：信号槽。局面变化通知界面刷新，AI 算完通知控制器。
- **组合**：`GameController` 拥有 `ChessGame` 和两个 `Player`。
- **封装**：`StatsRepository` 把文件格式藏在类里，界面只调用 `addResult()`、`summary()`。
- **多线程**：AI 在后台线程计算，界面不卡；线程只拿 `ChessGame` 的副本，不共享数据。
- **文件操作**：战绩文件、设置文件。
- **（P2）消息类层次**：`NetMessage` 抽象基类加若干派生类，用工厂函数从一行文本解析出对应的消息对象。

测试：`StatsRepository` 和 `Settings` 写一个读写测试（`tests/app/`）；界面部分按第 10 节的手工测试清单逐项点一遍，截图留给报告“系统测试”一节用。

### 6.3 两人共同负责

- 第 5 节的接口头文件。
- 顶层 `CMakeLists.txt`（各自维护自己模块那一段）。
- 每个里程碑的集成测试和 Windows 编译验证。
- 报告的第 1 章（系统分析）和 2.1 节（总体设计）两人可以共用素材，但要各自用自己的话写；2.2 节以后重点写自己的部分。

## 7. 实验知识点的运用

实验 2（类和对象基础编程 1）和实验 3（类和对象基础编程 2）练过的知识点，在课设里都有自然的用处。写代码时按下表落实；写报告和答辩时，可以把“实验里怎么做”和“课设里为什么这样做”对比着讲。原则是**哪里真的需要才用**，不为了凑知识点硬加。

### 7.1 对照表

| 知识点 | 实验出处 | 课设里的用法 | 负责 |
|---|---|---|---|
| 构造、拷贝构造、移动构造、析构及调用时机 | 实验 2 任务 1（类 `T`） | `Board` 的五个特殊成员函数都明确写出：拷贝构造做深拷贝；移动构造直接接管棋子，`replayTo()` 按值返回棋局时不用整盘复制 | A |
| 深拷贝和浅拷贝 | 实验 3 任务 2～4（`vector`、`vectorInt`、`Matrix`） | `Board` 的拷贝构造逐个调用 `clone()`。AI 要在副本上试走，浅拷贝会改到界面上正在显示的那一盘 | A |
| static 成员统计对象个数 | 实验 2 任务 1（`get_cnt()`）、任务 3（`total_cnt`） | `Piece::liveCount()` 统计存活的棋子对象数；测试里拷贝棋盘、悔棋、销毁棋盘之后检查这个数是否回到原值，证明没有内存泄漏 | A |
| static 数据成员要在 `.cpp` 里定义 | 实验 2 任务 1 问题 2 | 上面的计数器、`GameRecord::FORMAT_VERSION` 都在 `.cpp` 里定义，否则多个文件包含头文件会重复定义 | A |
| 公有常量类属性 | 实验 2 任务 2、4（`doc`） | `GameRecord::FORMAT_VERSION` 写进棋谱文件头，读档时检查版本 | A |
| const 对象、const 成员函数、const 引用参数 | 实验 2 任务 2 问题 1 | 所有查询函数都是 const。`ChessGame::board()` 返回 `const Board&`，界面只能看、不能改，想改局面只能调用 `makeMove()`，绕不开规则检查 | A 定义，B 遵守 |
| 返回 const 引用还是返回值 | 实验 3 任务 1 问题 3 | `board()`、`history()` 返回 const 引用，避免复制；`legalMoves()` 是现算的，按值返回 | A |
| 运算符重载（函数和运算的关系） | 实验 2 任务 2 问题 2 | `Position` 的 `==`、`!=`；`Position + Offset` 让走法生成写成 `from + step`；`operator<<` 在测试里打印走法 | A |
| 友元的取舍 | 实验 2 任务 2 问题 3 | 公共接口够用时不用友元。真要用（例如测试需要看内部状态），在注释里写清楚理由。报告里可以说明这个取舍 | 两人 |
| 命名空间里的自由函数 | 实验 2 任务 4（方案 2） | 不需要保存状态的工具函数放命名空间：`rules::inPalace()`、`rules::hasCrossedRiver()`、`notation::toChinese()` | A |
| 异常 throw / try / catch | 实验 2 任务 1 问题 4、任务 4（分母为 0） | 解析 FEN、棋谱、战绩文件时格式错误抛 `std::invalid_argument`，在读档、读设置的函数里 catch 并转成提示。实验里看到过：异常没人接，程序直接崩溃 | A 抛，B 接 |
| 后台线程里的异常 | 实验 2 任务 1 问题 4 的延伸 | AI 在后台线程计算，线程函数里要 try/catch，否则一个异常就让整个程序退出 | B |
| enum class 和字符串互转（忽略大小写） | 实验 2 任务 3（`PlayerControl::parse`） | 对局模式、难度在设置文件和棋谱里存成字符串，读回时解析；联机消息按类型名解析成对应的消息对象 | B |
| 控制类 | 实验 2 任务 3（播放控制器） | `GameController` 就是课设版的控制类：接收新局、悔棋、认输、求和、提示等操作，按当前状态决定能不能做、怎么做 | B |
| 组合（has-a）和生命周期 | 实验 3 任务 1（`Window` 和 `Button`） | `ChessGame` 拥有 `Board`，`GameController` 拥有 `ChessGame` 和两个 `Player`，`AIPlayer` 拥有 `AIStrategy`，这些是组合。`BoardWidget` 只拿着指向 `ChessGame` 的 const 指针，不管它的生命周期，这是关联。类图上要画成不同的线 | 两人 |
| public 和 private 的取舍 | 实验 3 任务 1 问题 2 | 只把调用方需要的函数设为 public。“走完这步后自己是否被将军”这类内部检查设为 private，外面只能调用 `isLegal()` | 两人 |
| `array`、`vector`、`string` | 实验 3 | 棋盘用 `std::array` 定长二维数组；走法列表和历史记录用 `vector` | 两人 |
| 算法库加 lambda：`any_of`、`find_if`、`count`、`sort` | 实验 3 任务 1 问题 4、任务 5 | `any_of` 判断是否还有合法走法（困毙）；`find_if` 找将帅位置；`count` 统计局面重复次数；`sort` 把吃大子的走法排前面，让 α-β 剪枝剪得更多 | 两人 |
| `push_back` 和 `emplace_back` | 实验 3 任务 1 问题 4 | 生成走法、记录历史时用 `emplace_back(from, to)` 原地构造（所以 `Move` 写了构造函数） | 两人 |
| `vector` 和 `map` 的取舍 | 实验 3 任务 1 问题 5 | 战绩按“模式 + 难度”存在 `std::map` 里，显示时自动有序；局面重复计数用 `unordered_map`，只查不排 | B / A |
| 多文件结构、声明和实现分离 | 实验 2、3 | 一个类一对文件。头文件里能用前置声明就不 include（`Piece.h` 里只写 `class Board;`），改一个头文件时不用重新编译一大片 | 两人 |

### 7.2 答辩时可以对比讲的例子

- **深拷贝**：实验 3 的 `Matrix` 用裸指针，自己 `new`、自己 `delete`，忘写拷贝构造就会两个对象释放同一块内存。`Board` 用 `unique_ptr`，编译器干脆不让默认拷贝，逼着你写出深拷贝；析构时也不用手动释放。再用 `Piece::liveCount()` 证明没有泄漏。
- **控制类和字符串解析**：实验 2 的 `PlayerControl` 把用户输入解析成 `ControlType` 再执行。`GameController` 是同样的思路，只是操作来自按钮和菜单，执行前还要看当前对局状态。
- **函数和运算符**：实验 2 里 `add(c1, c2)` 和 `c1 + c2` 的对比。走法生成里写 `from + Offset{-1, 0}`，比写成 `Position{from.row - 1, from.col}` 更容易看懂，也更不容易写错。
- **组合和关联**：实验 3 里窗口拥有按钮。课设里控制器拥有玩家、玩家拥有 AI 策略，而棋盘控件只是“看着”棋局。

### 7.3 实验还没覆盖、课设要用的

继承、虚函数、抽象类、多态（第 6 节的三套继承体系），智能指针，Qt 的信号槽，多线程。这些是课设的重点，也是答辩最容易被问的地方。按 [AGENTS.md](../AGENTS.md) 5.1 节的要求，AI 写到这些地方时要单独讲清楚。

## 8. 怎样并行推进

1. **先定接口**：第 5 节的 6 个头文件两人一起写，合入 `main` 后冻结。
2. **A 尽快交初版**：A 先交一个“能用但不完整”的 core：`Board::standard()`、所有棋子的 `candidateMoves()`、`makeMove()` 先不检查送将。B 拿到就能画真实棋盘、点子走子。之后 A 补全规则，接口不变，B 不用改代码。
3. **先交随机 AI**：A 第一周就交 `RandomStrategy`（几十行），B 用它把 `AIPlayer`、后台线程、人机流程全部做通；A 后面换成真正的搜索，B 不用改代码。
4. **B 不等 A**：在 A 的初版出来之前，B 做 CMake 骨架、主窗口框架、棋盘绘制（只需要 `Board::pieceAt()`）、对话框、战绩和设置的读写，这些都不依赖规则。
5. **A 不等 B**：A 全程用命令行测试程序验证，还可以写一个“AI 对 AI”的命令行程序看 AI 下得怎么样。
6. **定期集成**：每个里程碑两人把分支合到 `main`，一起在 Mac 和 Windows 上跑一遍。

## 9. 时间线

| 阶段 | 日期 | 成员 A | 成员 B | 里程碑 |
|---|---|---|---|---|
| 0 | 12-03 到 12-06 | 一起写接口头文件；`Types`、`Board::standard()`、`RandomStrategy` | 一起写接口头文件；CMake 骨架、空主窗口；两人的电脑都能编译 | 接口冻结 |
| 1 | 12-07 到 12-13 | 7 种棋子走法、送将和照面过滤、将死和困毙、撤销；走法计数测试 | 棋盘绘制和点击走子、高亮、`Player` 体系、`GameController`、`AIPlayer` 接随机 AI、悔棋 | **M1（12-13）**：本地双人能下完一盘，人机（随机）能走 |
| 2 | 12-14 到 12-20 | `Evaluator`、`GreedyStrategy`、`MinimaxStrategy`；中文记谱；`GameRecord` 读写和复盘 | 新对局对话框、着法列表、存档读档界面、复盘窗口、战绩、设置 | **M2（12-20）**：P0 全部完成，P1 大部分完成 |
| 3 | 12-21 到 12-25 | AI 调速和难度调参、和棋规则、补测试；有余力做残局或评分曲线 | 认输、求和、提示一步、界面美化；有余力做联机或计时 | **M3（12-25）**：功能冻结，之后只修 bug |
| 4 | 12-26 到 12-30 | 修 bug、写报告 | 修 bug、写报告、打包源码 | **12-30 22:00 前提交** |

报告不要拖到最后一周才开始：每个里程碑结束时，把这一阶段的类图、关键代码、测试截图先存到 `docs/` 里。

## 10. 手工测试清单（报告“系统测试”一节用）

- 每种棋子的正常走法和受限情况（蹩马腿、塞象眼、炮隔子吃、兵过河前后）
- 将军提示、送将被拒绝、将帅照面被拒绝
- 将死和困毙后弹出结果，战绩加一
- 人机三档难度各下一盘，困难档思考时界面能拖动、不卡死
- 人机模式下悔棋，AI 正在思考时悔棋
- 存档后关掉程序，读档继续下
- 复盘：前进、后退、跳到最后
- 认输、求和
- 联机（如果做了）：建房、加入、走棋、断线

## 11. 风险和对策

| 风险 | 对策 |
|---|---|
| A 的进度拖住 B | 第 8 节的初版 core 和随机 AI；B 的前期工作都不依赖规则 |
| AI 太慢 | 依次做：α-β 剪枝、吃子优先排序、迭代加深加时间上限。还不够快时，AI 内部可以换成轻量的数组棋盘，但 `AIStrategy` 接口不变 |
| AI 思考时界面卡住 | 后台线程计算，只传 `ChessGame` 副本 |
| Mac 能编译、Windows 不能 | 每个里程碑在 Windows 上编译一次，遵守 AGENTS.md 第 4 节的编码约定 |
| 联机做不完 | 联机是 P2，M3 前没开始就放弃，不影响评分底线 |
| 演示日期提前 | 尽快向老师确认；如果提前，M2 和 M3 相应提前 |

## 12. 待确定

- [ ] 谁是 A、谁是 B，谁当组长（源码由组长提交）
- [ ] 系统演示的日期
- [ ] 是否做联机（建议 M2 后看进度再定）

# 成员 A 的 AI 使用记录

- 姓名：吴康宇
- 负责模块：`src/core/`、`src/ai/`、`src/record/`、`tests/core/`

记录规则见 [AGENTS.md](../../AGENTS.md) 第 6 节。AI 每次帮完忙会在本文件末尾追加一条，“使用者自己完成或修改的部分”由本人填写。期末写报告“附2 AI使用报告”时按本文件整理。
## 2026-12-08 编写 `src/core/Type.h`：基础类型、运算符重载和一步棋的流式输出
- 工具：Trae + MiniMax-M3.1-flash
- 让 AI 做了什么：
  - 辅助完成 `Position`、`Move` 的运算符重载：`Position` 的 `==`、`!=`，`Position + Offset`（走法生成里可以写成 `from + Offset{-1, 0}`），`Move` 的 `==`、`!=`。AI 讲解了重载的写法和用途，并给出写法建议。
  - 辅助完成一步棋的流式输出 `std::ostream& operator<<(std::ostream& os, const Move& move)`，按 ICCS 坐标输出，例如炮二平五输出 `h2e2`，命令行测试失败时方便看是哪一步。AI 讲解了为什么要重载 `<<`、怎样把坐标拼成字符串。
  - 同一段对话里还讲解了 `PieceType` 枚举与 plan 第 5.1 节的对应关系，以及 `Move() = default;` 的作用（声明了带参构造函数后编译器不再自动生成默认构造函数）。
- AI 改动的文件：无（`src/core/Type.h` 的代码由使用者录入）
- 解决了什么问题：弄清了 `Position`、`Move` 为什么要重载运算符，重载后走法生成和测试输出的写法更简单；`operator<<` 让 `Move` 可以直接用 `std::cout` 打印，不用在测试里手写打印函数。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-08 检查 `src/core/Type.h` 和 `src/core/Type.cpp`，定位编译错误和两处无限递归

- 工具：Trae + MiniMax-M3.1-flash
- 让 AI 做了什么：
  - `src/core/Type.cpp` 第 39 到 45 行的 `std::ostream& operator<<(std::ostream& os, const Move& move)` 是 AI 写的：按 ICCS 坐标输出一步棋，列用 `a` 到 `i`，行号用 `ROWS - 1 - pos.row`，用 `const Position ends[2]` 依次输出起点和终点，返回 `os` 以便连续输出。
- AI 改动的文件：无（只做检查和定位，没有改 `src/core/` 下的源码；改动由使用者自己做）
- 解决了什么问题：找出下面这些问题，AI 没有直接改，交给使用者自己修。
- 编译错误：`Type.h` 第 6 行 `enum class Side {Red , Blacj};` 把 `Black` 拼成了 `Blacj`，`ChangeSide` 里的 `Side::Black` 报 `no member named 'Black' in 'Side'`。
  - 运行时崩溃：`Position::operator==` 的函数体是 `return *this == other;`，自己调用自己，无限递归导致栈溢出（实测进程退出码 139）。应改成比较 `row` 和 `col`。`Move::operator==` 有同样的问题，应改成比较 `from` 和 `to`。两个 `operator!=` 写的是 `!(*this == other)`，写法本身对，但依赖 `==`，所以要先修 `==`。clang 的 `-Winfinite-recursion` 能报出这两处。
  - 接口命名和 plan 第 5.1 节不一致：常量是 `ROWS`、`COLS`，plan 里是 `BOARD_ROWS`、`BOARD_COLS`；函数是 `ChangeSide`，plan 里是 `opposite`。这是公共接口文件，队友 B 按 plan 的名字写代码会对不上。另外 AGENTS.md 第 4 节要求函数用小驼峰。
  - `CMakeLists.txt` 第 16 行引用的 `tests/core/test_types.cpp` 还不存在，CMake 配置阶段就失败。
  - `tests/core/test_types.cpp` 是 AI 生成的测试程序（使用者确认由 AI 生成）：用 `check(条件, 说明)` 逐条断言 `opposite`、`Position::isValid`、`Position + Offset`、`Position` 和 `Move` 的 `==` 与 `!=`，以及 `operator<<` 输出 `h2e2`；全部通过打印 `all passed` 并返回 0，有失败返回 1 供 `ctest` 判定。
  - 上面列出的问题都是靠这个测试找出来的：`Blacj` 拼写和 `#include "Types.h"` 路径错会让测试编译不过，`operator==` 无限递归会让测试一运行就崩溃（把递归改回去实测，测试进程退出码 139）。使用者修完后 `cmake --build` 通过，`ctest` 结果 1/1 Passed。
  - 补充说明：本条记录里 AI 产出的文件是 `tests/core/test_types.cpp`；`src/core/Types.h`、`src/core/Types.cpp` 的修改由使用者自己完成。

## 2026-12-14 为 `Rules` 和 `Piece` 编写命令行测试并接入 CMake

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：
  - 新建 `tests/core/test_rules.cpp`：参照 `test_types.cpp` 的匿名命名空间 `failures` + `check()` 写法，测试 `rules::inPalace()`（红方九宫四角和中心、越界格子 `{6,4}`/`{8,2}`/`{8,6}`、红方查黑方九宫、黑方九宫、棋盘外 `{-1,4}`）和 `rules::hasCrossedRiver()`（红方第 5/6/4/0 行、黑方第 3/4/5 行、棋盘外格子）。
  - 新建 `tests/core/test_piece.cpp`：在匿名命名空间写测试专用派生类 `TestPiece`，用 `override` 实现全部纯虚函数，`clone()` 返回 `std::make_unique<TestPiece>(*this)`；测试 `side()`、构造/拷贝构造/出作用域析构时 `Piece::liveCount()` 的变化、`std::unique_ptr<Piece>` 调用虚函数的动态绑定、`clone()` 返回新地址且阵营和种类不变、`reset()` 后计数减一，并以开头记下的 `Piece::liveCount()` 为基准比较。
  - 修改 `CMakeLists.txt` 中成员 A 的部分：`chess_core` 加入 `src/core/Rules.cpp` 和 `src/core/Piece.cpp`，新增 `test_rules`（`core_rules`）和 `test_piece`（`core_piece`）两个测试。
- AI 改动的文件：`tests/core/test_rules.cpp`、`tests/core/test_piece.cpp`、`CMakeLists.txt`、`docs/ai-log/member-a.md`（未改动 `src/` 下任何文件）
- 解决了什么问题：用命令行测试验证九宫/过河边界判断以及 `Piece` 的 `static liveCount_` 计数、拷贝构造和虚函数多态行为；`cmake -S . -B build -G Ninja`、`cmake --build build` 编译通过，`ctest --test-dir build --output-on-failure` 3 个测试（`core_types`、`core_rules`、`core_piece`）全部通过。另外发现 `src/core/Rules.h/.cpp`、`src/core/Piece.h/.cpp` 缺少 AGENTS.md 要求的首行“负责人”注释，几个文件末尾没有换行，代码风格细节（如 `inPalace (` 括号前多空格）与约定不完全一致，仅反馈给使用者未修改。
- 使用者自己完成或修改的部分：Rules、Piece 四个文件是自己录入的，你还按 review 改了函数名。
## 2026-12-14 编写 `PieceFactory` 测试并接入 CMake

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：
  - 新建 `tests/core/test_piece_factory.cpp`：仿照 `test_piece.cpp` 写 `check()` 记录失败次数；写辅助函数 `checkPiece(PieceType type, Side side, const std::string& name, int value, char letter)`，检查 `PieceFactory::create()` 返回棋子的 `type()`、`side()`、`name()`、`value()`、`toFenChar()`、`clone()`（地址不同且类型和阵营不变）以及 `fromFenChar()`（非空且类型和阵营正确）。在 `main()` 中对红黑双方共 14 种棋子各调用一次 `checkPiece()`，并测试 `fromFenChar('x')`、`fromFenChar('1')`、`fromFenChar('/')` 返回空指针，最后检查 `Piece::liveCount()` 回到开头的值。
  - 修改 `CMakeLists.txt` 中成员 A 的部分：`chess_core` 按顺序加入 `General.cpp`、`Advisor.cpp`、`Elephant.cpp`、`Horse.cpp`、`Chariot.cpp`、`Cannon.cpp`、`Soldier.cpp`、`PieceFactory.cpp`；新增测试程序 `test_piece_factory`（测试名 `core_piece_factory`）。
- AI 改动的文件：`tests/core/test_piece_factory.cpp`、`CMakeLists.txt`、`docs/ai-log/member-a.md`（未改动 `src/` 下的棋子源码和 `docs/plan.md`）
- 解决了什么问题：验证工厂按种类和阵营创建 7 种棋子的类型、显示用字、子力价值、FEN 字母互转和 `clone()` 行为，并通过 `Piece::liveCount()` 确认测试中创建的棋子都已自动释放；`cmake --build build` 编译通过，`ctest --test-dir build --output-on-failure` 4 个测试（`core_types`、`core_rules`、`core_piece`、`core_piece_factory`）全部通过。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-14 把 `Board.cpp` 加入 CMake 构建

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：检查项目后把 `CMakeLists.txt` 里 `chess_core` 静态库漏掉的 `src/core/Board.cpp` 补进去。
- AI 改动的文件：`CMakeLists.txt`、`docs/ai-log/member-a.md`
- 解决了什么问题：`Board.h`/`Board.cpp` 是新文件（`git status` 显示尚未跟踪），之前 `chess_core` 只列了 `Types.cpp`、`Rules.cpp` 和 7 个棋子加工厂的源文件，没有 `Board.cpp`，导致 `Board` 类的实现不会被编译进库。补上后 `cmake --build build` 重新配置并编译通过，`ctest --test-dir build --output-on-failure` 4 个测试全部通过。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-14 编写 `Board` 测试 `tests/core/test_board.cpp` 并接入 CMake

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：
  - 新建 `tests/core/test_board.cpp`：仿照 `test_piece_factory.cpp` 的匿名命名空间 `failures` 加 `check(bool, const char*)` 写法，并写了几个普通辅助函数：`countPieces()` 数棋盘上的棋子数、`isPieceAt()` 判断某格是否为指定阵营和种类、`fenThrowsInvalidArgument()` 检查 `Board::fromFen()` 是否抛 `std::invalid_argument`、`placeThrowsOutOfRange()` 和 `moveThrowsInvalidArgument()` 检查 `placePiece()` / `movePiece()` 的异常。
  - 测试内容覆盖：空棋盘（`isEmpty`、`pieceAt` 越界、空棋盘 FEN）；放子、走子、吃子和 `takePiece`，以及每一步 `Piece::liveCount()` 的变化；`Board::standard()` 的 32 个子、FEN 和抽查格子；拷贝构造的深拷贝（地址不同、改副本不影响原棋盘）；拷贝赋值（重复赋值不残留旧子、`Board& same` 自赋值）；移动构造和移动赋值（不复制棋子、原棋盘变空）；FEN 来回转换；9 种格式错误的 FEN 都抛 `std::invalid_argument` 且不泄漏棋子。每组测试放在独立大括号内，结束后检查 `liveCount` 回到 `main()` 开头记下的基准值。
  - 检查 `CMakeLists.txt` 时发现还没有 `test_board` 的构建和测试注册（与需求描述不一致），补上了 `add_executable(test_board tests/core/test_board.cpp)`、`target_link_libraries(test_board PRIVATE chess_core)`、`add_test(NAME core_board COMMAND test_board)`。
- AI 改动的文件：`tests/core/test_board.cpp`、`CMakeLists.txt`、`docs/ai-log/member-a.md`（未改动 `src/core/Board.h`、`src/core/Board.cpp` 和 `docs/plan.md`）
- 解决了什么问题：验证 `Board` 的棋子存放、五个特殊成员函数、`toFen()`/`fromFen()` 和异常行为，并通过 `Piece::liveCount()` 确认拷贝、移动、吃子、`takePiece` 和 `fromFen()` 抛异常时都没有泄漏棋子；`cmake --build build` 编译通过，`ctest --test-dir build --output-on-failure` 5 个测试（`core_types`、`core_rules`、`core_piece`、`core_piece_factory`、`core_board`）全部通过。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-14 实现 7 种棋子的走法生成 `candidateMoves`

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：按中国象棋规则补全 7 个棋子派生类的 `candidateMoves(const Board&, Position)`：`General` 和 `Advisor` 用九宫范围判断加横竖/斜向一步偏移；`Elephant` 用 `steps`/`eyes` 数组判断田字走法、不能过河和塞象眼；`Horse` 用 `jumps`/`legs` 数组判断日字走法和蹩马腿；`Chariot` 四方向 `while (to.isValid())` 逐格扫描，空格继续、遇子停在第一格；`Cannon` 四方向逐格扫描并用 `jumped` 标记是否越过炮架，越过前空格可走、越过后的第一个棋子可吃；`Soldier` 按阵营向前一格，`hasCrossedRiver(from, side())` 为真时再加左右各一格，不生成后退。每个函数都只调用现成的 `canLandOn()`、`rules::inPalace()`、`rules::hasCrossedRiver()`、`board.isEmpty()`，并补上需要的 `<vector>`、`Board.h`、`Rules.h` 头文件。
- AI 改动的文件：`src/core/General.cpp`、`src/core/Advisor.cpp`、`src/core/Elephant.cpp`、`src/core/Horse.cpp`、`src/core/Chariot.cpp`、`src/core/Cannon.cpp`、`src/core/Soldier.cpp`、`docs/ai-log/member-a.md`（只改这 7 个文件里的 `candidateMoves` 和所需 `#include`，未动头文件和其他函数）
- 解决了什么问题：把 7 种棋子的候选落点生成从空实现补成可用实现，统一排除出界和己方棋子；不检查走后是否被将军、也不处理将帅照面（留给后续规则函数）。`cmake -S . -B build -G Ninja`、`cmake --build build` 编译通过，`ctest --test-dir build --output-on-failure` 5 个已有测试全部通过（现有测试未覆盖 `candidateMoves`，还需补走法测试）。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-14 在 CMakeLists.txt 中接入走法测试 `test_moves`

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：按截图要求在 `CMakeLists.txt` 末尾 `test_board` 那段后面追加 `add_executable(test_moves tests/core/test_moves.cpp)`、`target_link_libraries(test_moves PRIVATE chess_core)`、`add_test(NAME core_moves COMMAND test_moves)`。
- AI 改动的文件：`CMakeLists.txt`、`docs/ai-log/member-a.md`
- 解决了什么问题：把走法测试程序 `tests/core/test_moves.cpp` 接入构建和 `ctest`，测试名为 `core_moves`。当前仓库里还没有 `tests/core/test_moves.cpp`，所以暂时无法配置/编译通过，等该测试文件写好后再运行构建验证。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-14 编写棋子走法测试 `tests/core/test_moves.cpp`

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：
  - 新建 `tests/core/test_moves.cpp`，沿用 `test_board.cpp` 的匿名命名空间 `failures` 和 `check(bool, const char*)` 风格；写辅助函数 `put(Board&, char, int, int)` 调用 `PieceFactory::fromFenChar()` 摆子、`movesOf()` 取某格棋子的候选落点、`hasMove()` 用 `std::find` 判断落点是否存在（不要求顺序）。
  - 每种棋子一个测试函数：`testGeneral` 测红帅九宫中心和角上、不能出九宫/斜走、黑将九宫；`testAdvisor` 测中心 4 步、角上 1 步；`testElephant` 测 4 步、塞象眼、红相和黑象不能过河、黑象 4 步；`testHorse` 测空旷 8 步、蹩马腿少 2 步、角上 2 步、吃对方子、不能落自己子；`testChariot` 测空盘 17 步、被己方子挡住、吃对方子不能越过；`testCannon` 测空盘 17 步、隔一子吃、紧挨子不能吃、炮架后空格不能停、隔两子不能吃后面的子、炮架后为己方子、己方子作炮架；`testSoldier` 测红兵未过河/过河、不能后退、底线只能左右、边线不出界、黑卒未过河和过河。
  - 新增 `testStandardOpening`：统计 `Board::standard()` 开局所有红子和黑子的 `candidateMoves` 个数之和，分别检查为 44。
- AI 改动的文件：`tests/core/test_moves.cpp`、`docs/ai-log/member-a.md`
- 解决了什么问题：为 7 种棋子的 `candidateMoves` 补上命令行测试，覆盖九宫、过河、塞象眼、蹩马腿、车炮挡子与炮架等规则；`cmake -S . -B build -G Ninja`、`cmake --build build` 编译通过，`ctest --test-dir build --output-on-failure` 6 个测试全部通过（含新增的 `core_moves`）。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-14 编写将军与帅将照面测试 `tests/core/test_check.cpp`

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：新建 `tests/core/test_check.cpp`，沿用 `test_moves.cpp` 的 `failures`、`check()` 和 `put()` 写法，测试 `Board::findGeneral()`（标准开局、帅将不在原位、空棋盘、只有一方有帅）、`Board::isAttackedBy()`（车直攻和挡子、用错 attacker 阵营、马日字和蹩马腿、炮无炮架/一个炮架/己方炮架/隔两个子）、`Board::isInCheck()`（标准开局、车马炮过河卒将军、蹩马腿不算将军、卒在帅身后不算将军、只有一方被将军、无帅返回 false）以及将帅照面（同列全空双方被将军但不算普通攻击、中间有子、不同列、双方离开底线仍照面）。在 `CMakeLists.txt` 末尾加入 `test_check` 可执行文件和 `core_check` 测试。
- AI 改动的文件：`tests/core/test_check.cpp`、`CMakeLists.txt`、`docs/ai-log/member-a.md`（未修改 `src/` 下任何文件）
- 解决了什么问题：补上将军、被攻击和将帅照面的测试。运行时 `test_check` 有 4 条期望 `isAttackedBy()` 返回 false 的检查失败，原因在 `src/core/Board.cpp` 的 `isAttackedBy()` 末尾缺少 `return false;`，编译器也报了 `-Wreturn-type` 警告；按要求没有改 `src/`，需要使用者自己在该函数循环结束后补上 `return false;`。其余 6 个已有测试全部通过。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-14 将 ChessGame 接入构建并编写对局测试 `tests/core/test_game.cpp`

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：按截图要求在 `CMakeLists.txt` 的 `chess_core` 库文件列表里、`src/core/PieceFactory.cpp` 下一行加上 `src/core/ChessGame.cpp` 并把右括号移到这一行末尾；在文件末尾追加 `test_game` 可执行文件和 `core_game` 测试。新建 `tests/core/test_game.cpp`，沿用匿名命名空间 `failures`、`check()`、`put()` 风格，编写测试函数：`testOpening` 测开局状态和 44 步；`testMoveCount` 用递归 `countMoves()` 测 depth 1/2/3 为 44/1920/79666 且局面复原；`testLegalMovesFrom` 测开局马炮走法数、空格、对方棋子、越界坐标（`ChessGame` 实际方法名为 `legaMovesFrom`）；`testIllegalMovesRejected` 测四类非法走子和开局 `undoMove()` 返回 false；`testSelfCheckRejected` 测送将走法被拒绝；`testFacingGeneralsRejected` 测走开挡子照面和帅移入同列被拒绝；`testHistoryAndCheck` 测 `MoveRecord` 字段、`givesCheck` 和 `isInCheck()`；`testUndoRestores` 测三步吃子后逐步悔棋还原 FEN、轮次和黑卒；`testLiveCountNoLeak` 测 `Piece::liveCount()` 在新建、吃子、深拷贝、悔棋和 `legalMoves()` 后的变化以及作用域结束恢复；`testBlackStarts` 测指定黑方先走的 44 步和起点都是黑子。
- AI 改动的文件：`CMakeLists.txt`、`tests/core/test_game.cpp`、`docs/ai-log/member-a.md`（未修改 `src/` 下任何文件）
- 解决了什么问题：把 `ChessGame.cpp` 编入 `chess_core` 库并补齐对局控制、悔棋、历史记录、将军记录和棋子计数不泄漏的命令行测试。`cmake -S . -B build -G Ninja`、`cmake --build build` 编译通过，`ctest --test-dir build --output-on-failure` 全部 8 个测试通过（其中 `core_game` 耗时约 4 秒，主要花在 depth=3 的走法统计）。注意 `ChessGame.h` 里方法名拼写是 `legaMovesFrom`（少一个 l），测试按现有接口调用，没有改头文件。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-16 编写对局状态、认输与 FEN 测试 `tests/core/test_game_status.cpp`

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：
  - 新建 `tests/core/test_game_status.cpp`，沿用 `test_game.cpp` 的匿名命名空间 `failures`、`check(bool, const char*)` 和 `put()` 写法；增加了构造局面的辅助函数 `mateInOneBoard()`、`checkmatedBoard()`、`redStalematedBoard()`、`blackStalematedBoard()` 和检查异常的 `fenThrowsInvalidArgument()`。
  - 测试内容覆盖：`testOpening()` 检查开局状态为 `Playing`、`EndReason::None` 和 FEN 带 `w`；`testCheckmateAfterMove()` 走一步红车将死黑方，检查判红方胜、原因 `Checkmate` 且黑方无合法走法；`testStalemate()` 分别构造红方、黑方没被将军但无路可走的困毙局面；`testDecidedPositionConstruction()` 直接构造已分胜负局面；`testUndoAfterCheckmate()` 检查将死后悔棋回到 `Playing`；`testResign()` 检查双方认输判负、认输后不能走子且局面不变、对局结束后再认输无效、走棋后认输再悔棋撤销认输；`testFenRoundTrip()` 检查走一步后 FEN 走子方变化、`fromFen()` 读回局面和走子方一致且历史为空、从将死/困毙 FEN 读入直接判出结果；`testMalformedFen()` 检查 14 种格式错误的 FEN 都抛出 `std::invalid_argument`。
- AI 改动的文件：`tests/core/test_game_status.cpp`、`docs/ai-log/member-a.md`（未修改 `src/` 和 `CMakeLists.txt`）
- 解决了什么问题：为 `ChessGame` 的胜负判定、认输、悔棋恢复状态和 FEN 读写补充命令行测试。`test_game_status` 能编译通过，但运行时失败：`ChessGame::makeMove()` 走完棋没有调用 `updateStatus()`，所以一步将死后 `status()` 仍为 `Playing`、`endReason()` 仍为 `None`；另外 `makeMove()` 没有在 `status_ != Playing` 时拒绝走子，导致认输后仍能走棋。按要求未改 `src/core/ChessGame.cpp`，这两处需要另行修复。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-16 重跑 `test_game_status` 与全部核心测试

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：使用者修复 `ChessGame::makeMove()` 后，重新编译并运行 `test_game_status`，再运行全部 `ctest` 测试。
- AI 改动的文件：`docs/ai-log/member-a.md`（未修改源码和测试文件）
- 解决了什么问题：确认 `test_game_status` 输出 `all passed`，全部 9 个测试（含 `core_game_status`）100% 通过。
- 使用者自己完成或修改的部分：（由使用者填写）

## 2026-12-16 为成员 A 的 `src/core/` 全部类文件补充注释

- 工具：pi（DeepSeek V4.1 Flash）
- 让 AI 做了什么：
  - 给 `src/core/` 下全部 26 个 `.h`/`.cpp` 文件补注释，并统一补上第一行 `// 负责人：成员 A（...）`。
  - 头文件中补充了每个类的职责简介、public 函数的作用/返回值/失败行为，以及私有成员和辅助函数的说明；实现了 7 种棋子的头文件和源文件补充了各自走法规则、价值，以及“`candidateMoves()` 不检查送将，由 `ChessGame` 统一过滤”的说明。
  - `Piece.h`/`Piece.cpp` 补充了抽象基类职责、`liveCount_` 计数用途、禁止赋值和 `canLandOn()` 规则；`Board.h`/`Board.cpp` 补充了深拷贝/移动语义、取放子异常、将帅照面单独判断、FEN 读写格式；`ChessGame.h`/`ChessGame.cpp` 补充了走棋、悔棋（恢复被吃子和重置状态）、认输、将死/困毙判定和 FEN 说明；`Rules`、`Types`、`PieceFactory` 补充了规则工具、坐标枚举和工厂转换说明。
  - 未修改 `tests/`、`src/ui/` 和任何代码逻辑，只增改注释。
- AI 改动的文件：`src/core/` 下 26 个 `.h`/`.cpp` 文件、`docs/ai-log/member-a.md`
- 解决了什么问题：代码回看时能快速了解每个类的职责、公共接口用法和特殊处理（深拷贝、指针所有权、将帅照面、困毙判负、FEN 格式等）；重新编译通过，`ctest --test-dir build --output-on-failure` 9 个测试全部通过。
- 使用者自己完成或修改的部分：（由使用者填写）

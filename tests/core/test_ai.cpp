// 负责人：成员 A（简单随机 AI 策略的测试）
#include <algorithm>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "ai/AIFactory.h"
#include "ai/GreedyStrategy.h"
#include "ai/RandomStrategy.h"
#include "core/Board.h"
#include "core/ChessGame.h"
#include "core/Piece.h"
#include "core/PieceFactory.h"
#include "core/Types.h"

namespace {

int failures = 0;

// 条件不成立就记一次失败，并打印是哪一条。
void check(bool ok, const char* what) {
    if (!ok) {
        ++failures;
        std::cerr << "FAILED: " << what << '\n';
    }
}

// 在棋盘上摆一个棋子：fenChar 是 FEN 字母，大写红方，小写黑方。
void put(Board& board, char fenChar, int row, int col) {
    board.placePiece(Position{row, col}, PieceFactory::fromFenChar(fenChar));
}

// 判断 move 是否在 moves 列表里。
bool containsMove(const std::vector<Move>& moves, const Move& move) {
    return std::find(moves.begin(), moves.end(), move) != moves.end();
}

// 判断当前局面的合法走法里有没有吃子走法。
bool hasCaptureMove(const ChessGame& game) {
    for (const Move& move : game.legalMoves()) {
        if (game.board().pieceAt(move.to) != nullptr) {
            return true;
        }
    }
    return false;
}

// 多个己方棋子都能吃子的局面：
//   红帅 (9,3)，黑将 (0,4)，双方不同列，不会将帅照面。
//   红车 (5,0) 可沿第 5 行吃黑车 (5,4)，黑车 value 为 900；
//   红马 (7,2) 可跳日字吃黑马 (6,0)，黑马 value 为 400；
//   红炮 (7,8) 隔黑卒 (6,8) 做炮架可吃黑卒 (4,8)，该卒 value 为 100。
//   红车吃黑车的路径第 5 行 (5,1)~(5,3) 为空，所以三个吃子走法互不阻挡。
//   这是能验证“多个己方棋子都有吃子选择时选价值最大”的局面。
Board multiCaptureBoard() {
    Board board;
    put(board, 'K', 9, 3);
    put(board, 'k', 0, 4);
    put(board, 'R', 5, 0);
    put(board, 'N', 7, 2);
    put(board, 'C', 7, 8);
    put(board, 'r', 5, 4);
    put(board, 'n', 6, 0);
    put(board, 'p', 6, 8);
    put(board, 'p', 4, 8);
    return board;
}

// 最值钱吃子会送将的局面：
//   红帅 (9,4)，黑将 (0,3)，黑车 (0,4) 与红帅同列，中间被红马 (5,4) 挡住。
//   红马 (5,4) 可以吃黑车 (3,3)（value 900），但离开第 4 列后黑车会直攻红帅，
//   所以这步不合法。红车 (7,8) 可以沿第 7 行吃黑马 (7,2)（value 400），
//   这步不影响红帅安全，是合法的次等吃子走法。
Board pinnedCaptureBoard() {
    Board board;
    put(board, 'K', 9, 4);
    put(board, 'k', 0, 3);
    put(board, 'r', 0, 4);
    put(board, 'N', 5, 4);
    put(board, 'r', 3, 3);
    put(board, 'R', 7, 8);
    put(board, 'n', 7, 2);
    return board;
}

// 没有子可吃的简单局面：红帅 (9,4)，黑将 (0,3)。
// 红帅合法走法只有 (9,4)->(8,4) 和 (9,4)->(9,5)，都没有吃子。
Board noCaptureBoard() {
    Board board;
    put(board, 'K', 9, 4);
    put(board, 'k', 0, 3);
    return board;
}

void testName() {
    RandomStrategy strategy(1u);
    check(strategy.name() == "简单", "RandomStrategy::name() 应返回“简单”");
}

void testThroughBasePointer() {
    // 用基类指针管理派生类对象，通过虚函数调用 name() 和 chooseMove()。
    std::unique_ptr<AIStrategy> strategy = std::make_unique<RandomStrategy>(2026u);
    check(strategy->name() == "简单",
          "通过 AIStrategy 基类指针调用 name() 应返回“简单”");

    ChessGame game;
    const std::string beforeFen = game.toFen();
    std::optional<Move> move = strategy->chooseMove(game);
    check(move.has_value(), "通过 AIStrategy 基类指针调用 chooseMove 应有结果");
    if (move.has_value()) {
        check(containsMove(game.legalMoves(), *move),
              "通过 AIStrategy 基类指针选出的走法应在 legalMoves() 中");
    }
    check(game.toFen() == beforeFen, "通过基类指针调用 chooseMove 不应修改棋局");
}

void testGreedyThroughBasePointer() {
    std::unique_ptr<AIStrategy> strategy = std::make_unique<GreedyStrategy>(2026u);
    check(strategy->name() == "普通",
          "通过 AIStrategy 基类指针调用 GreedyStrategy::name() 应返回“普通”");

    ChessGame game(multiCaptureBoard(), Side::Red);
    std::optional<Move> move = strategy->chooseMove(game);
    check(move.has_value(), "通过基类指针调用 GreedyStrategy::chooseMove 应有结果");
    if (move.has_value()) {
        check(*move == Move{Position{5, 0}, Position{5, 4}},
              "通过基类指针调用普通档应选吃价值最高的黑车");
    }
}

void testGreedyPicksMostValuableCapture() {
    ChessGame game(multiCaptureBoard(), Side::Red);
    const Move rookCapture{Position{5, 0}, Position{5, 4}};
    const Move horseCapture{Position{7, 2}, Position{6, 0}};
    const Move cannonCapture{Position{7, 8}, Position{4, 8}};
    const std::vector<Move> moves = game.legalMoves();
    check(containsMove(moves, rookCapture), "红车吃黑车的走法应合法");
    check(containsMove(moves, horseCapture), "红马吃黑马的走法应合法");
    check(containsMove(moves, cannonCapture), "红炮吃黑卒的走法应合法");

    int bestValue = 0;
    for (const Move& move : moves) {
        const Piece* target = game.board().pieceAt(move.to);
        if (target != nullptr && target->value() > bestValue) {
            bestValue = target->value();
        }
    }
    check(bestValue > 0, "多子可吃局面中应能算出最大吃子价值");

    GreedyStrategy strategy(7u);
    std::optional<Move> move = strategy.chooseMove(game);
    check(move.has_value(), "多子可吃局面中普通档 chooseMove 应有结果");
    if (move.has_value()) {
        const Piece* target = game.board().pieceAt(move->to);
        check(target != nullptr && target->value() == bestValue,
              "普通档应吃掉合法走法中 value 最大的对方棋子");
        check(*move == rookCapture, "普通档在多子可吃局面中应选择吃黑车");
    }
}

void testGreedyStandardOpening() {
    // 标准开局红炮可隔黑炮吃黑马（如 (7,1)->(0,1) 吃 (0,1) 的黑马），
    // 所以普通档应吃掉合法走法里价值最大的黑马（value 400）。
    ChessGame game;
    check(hasCaptureMove(game), "标准开局应存在吃子走法（红炮隔黑炮吃黑马）");
    int bestValue = 0;
    for (const Move& legal : game.legalMoves()) {
        const Piece* target = game.board().pieceAt(legal.to);
        if (target != nullptr && target->value() > bestValue) {
            bestValue = target->value();
        }
    }
    check(bestValue > 0, "标准开局应能算出最大吃子价值");

    const std::string beforeFen = game.toFen();
    GreedyStrategy strategy(2026u);
    std::optional<Move> move = strategy.chooseMove(game);
    check(move.has_value(), "标准开局普通档 chooseMove 应有结果");
    if (move.has_value()) {
        check(containsMove(game.legalMoves(), *move),
              "标准开局普通档选出的走法应合法");
        const Piece* target = game.board().pieceAt(move->to);
        check(target != nullptr && target->value() == bestValue,
              "标准开局普通档应吃掉价值最大的对方棋子");
    }
    check(game.toFen() == beforeFen, "标准开局普通档 chooseMove 不应修改棋局");
}

void testGreedySkipsIllegalBestCapture() {
    ChessGame game(pinnedCaptureBoard(), Side::Red);
    const Move illegalHigh{Position{5, 4}, Position{3, 3}};
    const Move legalSecond{Position{7, 8}, Position{7, 2}};
    check(!game.isLegal(illegalHigh), "红马吃黑车会暴露红帅，应不合法");
    check(!containsMove(game.legalMoves(), illegalHigh),
          "最值钱的吃子走法因为会送将不应出现在合法走法中");
    check(containsMove(game.legalMoves(), legalSecond), "红车吃黑马应合法");

    GreedyStrategy strategy(9u);
    std::optional<Move> move = strategy.chooseMove(game);
    check(move.has_value(), "送将挡路局面中普通档 chooseMove 应有结果");
    if (move.has_value()) {
        check(*move == legalSecond,
              "最值钱吃子送将时普通档应改吃次一等的子");
    }
}

void testGreedyNoCaptureMatchesRandomWithSameSeed() {
    ChessGame game(noCaptureBoard(), Side::Red);
    check(!hasCaptureMove(game), "测试局面不应有吃子走法");
    check(game.legalMoves().size() == 2, "测试局面应正好有 2 步合法走法");

    const unsigned int seed = 12345u;
    GreedyStrategy greedy(seed);
    RandomStrategy random(seed);
    std::optional<Move> greedyMove = greedy.chooseMove(game);
    std::optional<Move> randomMove = random.chooseMove(game);
    check(greedyMove.has_value() && randomMove.has_value(),
          "无子可吃局面中普通档和简单档都应有结果");
    if (greedyMove.has_value() && randomMove.has_value()) {
        check(containsMove(game.legalMoves(), *greedyMove),
              "无子可吃时普通档返回的走法应合法");
        check(game.board().pieceAt(greedyMove->to) == nullptr,
              "无子可吃时普通档返回的走法不应吃子");
        check(*greedyMove == *randomMove,
              "相同种子的普通档和简单档在无子可吃时应选出同一步");
    }
}

void testGreedyDoesNotModifyGame() {
    ChessGame game(multiCaptureBoard(), Side::Red);
    const std::string beforeFen = game.toFen();
    const std::vector<Move> beforeMoves = game.legalMoves();
    GreedyStrategy strategy(11u);
    std::optional<Move> move = strategy.chooseMove(game);
    check(move.has_value(), "普通档 chooseMove 应有结果");
    check(game.toFen() == beforeFen, "普通档 chooseMove 后棋盘和走子方不应变化");
    check(game.history().empty(), "普通档 chooseMove 后历史记录应为空");
    check(game.status() == GameStatus::Playing, "普通档 chooseMove 后状态应为进行中");
    check(game.legalMoves() == beforeMoves, "普通档 chooseMove 后合法走法列表应不变");
}

void testGreedyEndedGamesReturnNoMove() {
    {
        // 将死局面与前面 RandomStrategy 测试相同：黑将无路可走且被红车将军。
        Board board;
        put(board, 'K', 9, 3);
        put(board, 'N', 2, 2);
        put(board, 'R', 0, 0);
        put(board, 'k', 0, 4);
        ChessGame game(board, Side::Black);
        check(game.status() == GameStatus::RedWin
                  && game.endReason() == EndReason::Checkmate,
              "普通档测试用的将死局面应已判红方胜");
        GreedyStrategy strategy(1u);
        check(!strategy.chooseMove(game).has_value(),
              "被将死的对局普通档 chooseMove 应返回 nullopt");
    }
    {
        // 多子可吃局面红方直接认输，棋盘上仍然有红车吃黑车等吃子走法。
        ChessGame game(multiCaptureBoard(), Side::Red);
        check(hasCaptureMove(game), "认输前局面应有吃子走法");
        game.resign(Side::Red);
        check(game.status() == GameStatus::BlackWin
                  && game.endReason() == EndReason::Resign,
              "认输后应判黑方胜、原因为认输");
        check(hasCaptureMove(game), "认输后棋盘上仍应能生成吃子走法");
        GreedyStrategy strategy(2u);
        check(!strategy.chooseMove(game).has_value(),
              "认输后即使有子可吃普通档 chooseMove 也应返回 nullopt");
    }
}

void testAIFactory() {
    std::unique_ptr<AIStrategy> easy = AIFactory::create(Difficulty::Easy);
    check(easy != nullptr, "AIFactory::create(Easy) 应返回非空指针");
    if (easy != nullptr) {
        check(easy->name() == "简单", "AIFactory 创建的简单档 name() 应返回“简单”");
        ChessGame game;
        std::optional<Move> move = easy->chooseMove(game);
        check(move.has_value() && containsMove(game.legalMoves(), *move),
              "AIFactory 创建的简单档 chooseMove 应返回合法走法");
    }

    std::unique_ptr<AIStrategy> normal = AIFactory::create(Difficulty::Normal);
    check(normal != nullptr, "AIFactory::create(Normal) 应返回非空指针");
    if (normal != nullptr) {
        check(normal->name() == "普通", "AIFactory 创建的普通档 name() 应返回“普通”");
        ChessGame game(multiCaptureBoard(), Side::Red);
        std::optional<Move> move = normal->chooseMove(game);
        check(move.has_value(), "AIFactory 创建的普通档 chooseMove 应有结果");
        if (move.has_value()) {
            check(*move == Move{Position{5, 0}, Position{5, 4}},
                  "AIFactory 创建的普通档应遵守吃最大 value 棋子的规则");
        }
    }
}

void testGreedyVsRandomGame() {
    std::unique_ptr<AIStrategy> normal = AIFactory::create(Difficulty::Normal);
    std::unique_ptr<AIStrategy> easy = AIFactory::create(Difficulty::Easy);
    check(normal != nullptr && easy != nullptr, "对局测试创建两档策略应成功");
    if (normal == nullptr || easy == nullptr) {
        return;
    }

    ChessGame game;
    int steps = 0;
    bool ok = true;
    while (game.status() == GameStatus::Playing && steps < 200) {
        AIStrategy* strategy = (game.sideToMove() == Side::Red)
                                   ? normal.get()
                                   : easy.get();
        std::optional<Move> move = strategy->chooseMove(game);
        if (!move.has_value() || !game.makeMove(*move)) {
            ok = false;
            break;
        }
        ++steps;
    }
    check(ok, "普通档对简单档每一步 chooseMove 和 makeMove 都应成功");
    check(steps > 0, "普通档对简单档至少应走出一步");
}

void testAllFewLegalMovesEventuallyChosen() {
    // 局面：红帅 (9,4)，黑将 (0,3)，没有其他棋子。
    // 红帅在九宫内可尝试走 (8,4)、(9,3)、(9,5) 三格，其中 (9,3) 会与同列的黑将
    // (0,3) 中间无子照面，所以不合法；因此合法走法只有两步：
    //   (9,4)->(8,4) 和 (9,4)->(9,5)。
    Board board;
    put(board, 'K', 9, 4);
    put(board, 'k', 0, 3);
    ChessGame game(board, Side::Red);
    check(game.legalMoves().size() == 2, "测试局面的合法走法应正好有 2 步");

    const Move first{Position{9, 4}, Position{8, 4}};
    const Move second{Position{9, 4}, Position{9, 5}};
    RandomStrategy strategy(7u);
    bool sawFirst = false;
    bool sawSecond = false;
    for (int i = 0; i < 200; ++i) {
        std::optional<Move> move = strategy.chooseMove(game);
        check(move.has_value(), "合法走法很少的局面中 chooseMove 应始终有结果");
        if (!move.has_value()) {
            continue;
        }
        if (*move == first) {
            sawFirst = true;
        } else if (*move == second) {
            sawSecond = true;
        }
        check(*move == first || *move == second,
              "合法走法很少的局面中选出的走法应在两步合法走法之内");
    }
    check(sawFirst && sawSecond,
          "反复调用后每一种合法走法都应至少被选中过一次");
}

void testStandardOpeningChoices() {
    // 用默认构造函数创建，覆盖随机设备生成种子这一条路径。
    RandomStrategy strategy;
    ChessGame game;
    const std::string beforeFen = game.toFen();
    const std::vector<Move> beforeMoves = game.legalMoves();

    bool allHaveMove = true;
    bool allLegal = true;
    for (int i = 0; i < 100; ++i) {
        std::optional<Move> move = strategy.chooseMove(game);
        if (!move.has_value()) {
            allHaveMove = false;
            continue;
        }
        if (!containsMove(beforeMoves, *move)) {
            allLegal = false;
        }
    }
    check(allHaveMove, "标准开局反复调用 chooseMove 每次都应返回走法");
    check(allLegal, "标准开局选出的每一步都应在 legalMoves() 中");
    check(game.toFen() == beforeFen, "chooseMove 不应修改棋盘和走子方");
    check(game.history().empty(), "chooseMove 不应写入走棋历史");
    check(game.status() == GameStatus::Playing, "chooseMove 不应修改对局状态");
    check(game.legalMoves() == beforeMoves, "chooseMove 后合法走法列表应保持不变");
}

void testChoicesVaryWithRepeatedCalls() {
    RandomStrategy strategy(12345u);
    ChessGame game;
    std::optional<Move> first = strategy.chooseMove(game);
    check(first.has_value(), "同一局面第一次 chooseMove 应有结果");
    if (!first.has_value()) {
        return;
    }
    bool hasDifferent = false;
    for (int i = 0; i < 50; ++i) {
        std::optional<Move> move = strategy.chooseMove(game);
        check(move.has_value(), "同一局面连续 chooseMove 每次都应有结果");
        if (move.has_value() && *move != *first) {
            hasDifferent = true;
        }
    }
    check(hasDifferent, "同一对象连续调用 chooseMove 的结果不应总相同");
}

void testDifferentSeedsMayDiffer() {
    ChessGame game;
    std::vector<Move> choices;
    for (unsigned int seed = 1; seed <= 20; ++seed) {
        RandomStrategy strategy(seed);
        std::optional<Move> move = strategy.chooseMove(game);
        check(move.has_value(), "不同种子在同一局面下 chooseMove 都应有结果");
        if (move.has_value()) {
            choices.push_back(*move);
        }
    }
    bool allSame = !choices.empty();
    for (const Move& move : choices) {
        if (!(move == choices.front())) {
            allSame = false;
            break;
        }
    }
    check(!allSame, "不同种子在同一局面下的选择不应全部相同");
}

void testSameSeedSameSequence() {
    RandomStrategy firstStrategy(2026u);
    RandomStrategy secondStrategy(2026u);
    ChessGame firstGame;
    ChessGame secondGame;

    int steps = 0;
    bool sameChoices = true;
    bool allMoved = true;
    while (firstGame.status() == GameStatus::Playing && steps < 100) {
        std::optional<Move> firstMove = firstStrategy.chooseMove(firstGame);
        std::optional<Move> secondMove = secondStrategy.chooseMove(secondGame);
        if (!firstMove.has_value() || !secondMove.has_value()
            || *firstMove != *secondMove) {
            sameChoices = false;
            break;
        }
        if (!firstGame.makeMove(*firstMove) || !secondGame.makeMove(*secondMove)) {
            allMoved = false;
            break;
        }
        ++steps;
    }

    check(sameChoices, "相同种子的两个对象在相同对局中选出的走法应完全一样");
    check(allMoved, "相同种子对局中每一步 makeMove 都应成功");
    check(steps > 0, "相同种子对局至少应走出一步");
    check(firstGame.toFen() == secondGame.toFen(),
          "相同种子走完相同步数后棋盘和走子方应一致");
    check(firstGame.history().size() == secondGame.history().size(),
          "相同种子走完相同步数后历史长度应一致");
}

void testRandomGamesWithFixedSeeds() {
    const unsigned int seeds[] = {1u, 7u, 42u};
    for (unsigned int seed : seeds) {
        RandomStrategy strategy(seed);
        ChessGame game;
        int steps = 0;
        bool ok = true;
        while (game.status() == GameStatus::Playing && steps < 200) {
            std::optional<Move> move = strategy.chooseMove(game);
            if (!move.has_value() || !game.makeMove(*move)) {
                ok = false;
                break;
            }
            ++steps;
        }
        check(ok, "固定种子随机对局中每一步 chooseMove 和 makeMove 都应成功");
        check(steps > 0, "固定种子随机对局至少应走出一步");
    }
}

void testEndedGamesReturnNoMove() {
    {
        // 将死局面：黑将 (0,4) 被红车 (0,0) 横向将军，红马 (2,2) 控制黑将退路
        // (1,4)，红帅在 (9,3) 不与黑将同列。黑将的 (0,3)、(0,5) 被红车控制，
        // (1,4) 被红马控制，黑方无其他棋子，所以黑方被将死。
        Board board;
        put(board, 'K', 9, 3);
        put(board, 'N', 2, 2);
        put(board, 'R', 0, 0);
        put(board, 'k', 0, 4);
        ChessGame game(board, Side::Black);
        check(game.status() == GameStatus::RedWin
                  && game.endReason() == EndReason::Checkmate,
              "测试用的将死局面应已判红方胜、原因为将死");
        RandomStrategy strategy(1u);
        check(!strategy.chooseMove(game).has_value(),
              "被将死的对局 chooseMove 应返回 nullopt");
    }
    {
        // 红方困毙局面：红帅 (9,4) 没被将军；可走的 (9,3)、(9,5)、(8,4)
        // 分别被黑车 (8,3) 和 (8,5) 控制。黑将 (0,3) 与红帅不同列，
        // 不会形成将帅照面。红方没有其他棋子，所以无路可走但未被将军。
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'k', 0, 3);
        put(board, 'r', 8, 3);
        put(board, 'r', 8, 5);
        ChessGame game(board, Side::Red);
        check(game.status() == GameStatus::BlackWin
                  && game.endReason() == EndReason::Stalemate,
              "测试用的困毙局面应已判黑方胜、原因为困毙");
        RandomStrategy strategy(2u);
        check(!strategy.chooseMove(game).has_value(),
              "困毙的对局 chooseMove 应返回 nullopt");
    }
    {
        // 标准开局红方直接认输，对局结束原因为认输。
        ChessGame game;
        game.resign(Side::Red);
        check(game.status() == GameStatus::BlackWin
                  && game.endReason() == EndReason::Resign,
              "测试用的认输对局应已判黑方胜、原因为认输");
        RandomStrategy strategy(3u);
        check(!strategy.chooseMove(game).has_value(),
              "认输后的对局 chooseMove 应返回 nullopt");
    }
}

}  // namespace

int main() {
    testName();
    testThroughBasePointer();
    testGreedyThroughBasePointer();
    testGreedyPicksMostValuableCapture();
    testGreedyStandardOpening();
    testGreedySkipsIllegalBestCapture();
    testGreedyNoCaptureMatchesRandomWithSameSeed();
    testGreedyDoesNotModifyGame();
    testGreedyEndedGamesReturnNoMove();
    testAIFactory();
    testGreedyVsRandomGame();
    testAllFewLegalMovesEventuallyChosen();
    testStandardOpeningChoices();
    testChoicesVaryWithRepeatedCalls();
    testDifferentSeedsMayDiffer();
    testSameSeedSameSequence();
    testRandomGamesWithFixedSeeds();
    testEndedGamesReturnNoMove();

    if (failures == 0) {
        std::cout << "all passed\n";
    }
    return failures == 0 ? 0 : 1;
}

// 负责人：成员 A（对局胜负判定、认输与 FEN 的测试）
#include <iostream>
#include <stdexcept>
#include <string>

#include "core/Board.h"
#include "core/ChessGame.h"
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

// 红方走一步车就能将死黑方的局面：黑将 (0,4) 暂时安全，红车在 (1,0)。
Board mateInOneBoard() {
    Board board;
    put(board, 'K', 9, 3);
    put(board, 'N', 2, 2);
    put(board, 'R', 1, 0);
    put(board, 'k', 0, 4);
    return board;
}

// 已经被将死的局面：黑将 (0,4) 被红车 (0,0) 横向将军，红马控制 (1,4)。
Board checkmatedBoard() {
    Board board;
    put(board, 'K', 9, 3);
    put(board, 'N', 2, 2);
    put(board, 'R', 0, 0);
    put(board, 'k', 0, 4);
    return board;
}

// 红方被困毙的局面：红帅 (9,4) 没被将军，但三个可走格都被黑车控制。
Board redStalematedBoard() {
    Board board;
    put(board, 'K', 9, 4);
    put(board, 'k', 0, 3);
    put(board, 'r', 8, 3);
    put(board, 'r', 8, 5);
    return board;
}

// 黑方被困毙的局面：黑将 (0,4) 没被将军，但三个可走格都被红车控制。
Board blackStalematedBoard() {
    Board board;
    put(board, 'k', 0, 4);
    put(board, 'K', 9, 3);
    put(board, 'R', 1, 3);
    put(board, 'R', 1, 5);
    return board;
}

// ChessGame::fromFen() 对错误 FEN 应抛出 std::invalid_argument。
bool fenThrowsInvalidArgument(const std::string& fen) {
    try {
        ChessGame::fromFen(fen);
    } catch (const std::invalid_argument&) {
        return true;
    } catch (...) {
        return false;
    }
    return false;
}

void testOpening() {
    ChessGame game;
    check(game.status() == GameStatus::Playing, "开局状态应为对局进行中");
    check(game.endReason() == EndReason::None, "开局结束原因应为 None");
    check(game.toFen() == Board::standard().toFen() + " w",
          "开局 FEN 应带红方走子标记 w");
}

void testCheckmateAfterMove() {
    ChessGame game(mateInOneBoard(), Side::Red);
    check(game.status() == GameStatus::Playing, "一步将死前应处于进行中");
    check(game.makeMove(Move{Position{1, 0}, Position{0, 0}}),
          "红车 (1,0)->(0,0) 应合法");
    check(game.status() == GameStatus::RedWin, "红方将死黑方应判红方胜");
    check(game.endReason() == EndReason::Checkmate, "结束原因应为将死");
    check(game.isInCheck(), "被将死的黑方应处于被将军状态");
    check(game.legalMoves().empty(), "被将死的一方不应有合法走法");
    check(game.legalMovesFrom(Position{0, 4}).empty(),
          "被将死的黑将不应有合法走法");
}

void testStalemate() {
    {
        ChessGame game(redStalematedBoard(), Side::Red);
        check(game.status() == GameStatus::BlackWin, "红方困毙应判黑方胜");
        check(game.endReason() == EndReason::Stalemate, "红方困毙结束原因应为困毙");
        check(!game.isInCheck(), "红方困毙时不应被将军");
        check(game.legalMoves().empty(), "红方困毙时不应有合法走法");
    }
    {
        ChessGame game(blackStalematedBoard(), Side::Black);
        check(game.status() == GameStatus::RedWin, "黑方困毙应判红方胜");
        check(game.endReason() == EndReason::Stalemate, "黑方困毙结束原因应为困毙");
        check(!game.isInCheck(), "黑方困毙时不应被将军");
        check(game.legalMoves().empty(), "黑方困毙时不应有合法走法");
    }
}

void testDecidedPositionConstruction() {
    ChessGame game(checkmatedBoard(), Side::Black);
    check(game.status() == GameStatus::RedWin, "构造已将被死的局面应直接判红方胜");
    check(game.endReason() == EndReason::Checkmate, "构造已将被死的局面原因应为将死");
    check(game.isInCheck(), "构造的已将被死局面黑方应被将军");
    check(game.legalMoves().empty(), "构造的已将被死局面不应有合法走法");
}

void testUndoAfterCheckmate() {
    ChessGame game(mateInOneBoard(), Side::Red);
    const std::string beforeFen = game.board().toFen();
    check(game.makeMove(Move{Position{1, 0}, Position{0, 0}}),
          "将死的一步应合法");
    check(game.status() == GameStatus::RedWin, "将死后应判红方胜");
    check(game.undoMove(), "将死后有历史记录应能悔棋");
    check(game.status() == GameStatus::Playing, "将死后悔棋应回到对局进行中");
    check(game.endReason() == EndReason::None, "将死后悔棋结束原因应恢复为 None");
    check(game.sideToMove() == Side::Red, "将死后悔棋应重新轮到红方");
    check(game.board().toFen() == beforeFen, "将死后悔棋棋盘应恢复到走棋前");
}

void testResign() {
    {
        ChessGame game;
        game.resign(Side::Red);
        check(game.status() == GameStatus::BlackWin, "红方认输应判黑方胜");
        check(game.endReason() == EndReason::Resign, "认输结束原因应为认输");
    }
    {
        ChessGame game;
        game.resign(Side::Black);
        check(game.status() == GameStatus::RedWin, "黑方认输应判红方胜");
        check(game.endReason() == EndReason::Resign, "认输结束原因应为认输");
    }
    {
        ChessGame game;
        const std::string beforeFen = game.toFen();
        game.resign(Side::Red);
        check(!game.makeMove(Move{Position{7, 7}, Position{7, 4}}),
              "认输后不能再走子");
        check(game.toFen() == beforeFen, "认输后走子被拒局面应保持不变");
        check(game.history().empty(), "认输后走子被拒历史记录应保持为空");
        check(game.sideToMove() == Side::Red, "认输后走子被拒走子方应保持不变");
    }
    {
        ChessGame game;
        game.resign(Side::Red);
        game.resign(Side::Black);
        check(game.status() == GameStatus::BlackWin, "对局结束后再认输不应改变胜负");
        check(game.endReason() == EndReason::Resign, "对局结束后再认输原因仍应为认输");
    }
    {
        ChessGame game(checkmatedBoard(), Side::Black);
        game.resign(Side::Red);
        check(game.status() == GameStatus::RedWin, "将死后认输不应改变胜负");
        check(game.endReason() == EndReason::Checkmate, "将死后认输原因仍应为将死");
    }
    {
        ChessGame game;
        check(game.makeMove(Move{Position{7, 7}, Position{7, 4}}),
              "认输测试中红炮 (7,7)->(7,4) 应合法");
        game.resign(Side::Black);
        check(game.status() == GameStatus::RedWin, "走过棋后黑方认输应判红方胜");
        check(game.undoMove(), "认输后应能悔棋");
        check(game.status() == GameStatus::Playing, "认输后悔棋对局应回到进行中");
        check(game.endReason() == EndReason::None, "认输后悔棋结束原因应恢复为 None");
        check(game.sideToMove() == Side::Red, "认输后悔棋应重新轮到红方");
        check(game.board().toFen() == Board::standard().toFen(),
              "认输后悔棋棋盘应恢复到标准开局");
        check(game.history().empty(), "认输后悔棋历史记录应为空");
    }
}

void testFenRoundTrip() {
    ChessGame game;
    const std::string startFen = game.toFen();
    check(startFen == Board::standard().toFen() + " w", "开局 FEN 应以 w 结尾");

    check(game.makeMove(Move{Position{7, 7}, Position{7, 4}}),
          "FEN 测试中红炮 (7,7)->(7,4) 应合法");
    const std::string afterFen = game.toFen();
    check(afterFen == game.board().toFen() + " b", "走一步后 FEN 应以 b 结尾");
    check(game.sideToMove() == Side::Black, "走一步后应轮到黑方");

    ChessGame loaded = ChessGame::fromFen(afterFen);
    check(loaded.board().toFen() == game.board().toFen(),
          "从 FEN 读回后棋盘应一致");
    check(loaded.sideToMove() == Side::Black, "从 FEN 读回后应轮到黑方");
    check(loaded.history().empty(), "从 FEN 读回后历史记录应为空");
    check(loaded.toFen() == afterFen, "从 FEN 读回后再输出 FEN 应一致");
    check(loaded.status() == GameStatus::Playing, "从 FEN 读回后对局应仍在进行中");

    {
        Board board = checkmatedBoard();
        ChessGame decided = ChessGame::fromFen(board.toFen() + " b");
        check(decided.status() == GameStatus::RedWin,
              "从已将被死的 FEN 读入应直接判红方胜");
        check(decided.endReason() == EndReason::Checkmate,
              "从已将被死的 FEN 读入结束原因应为将死");
        check(decided.sideToMove() == Side::Black, "读入后走子方应与 FEN 一致");
        check(decided.legalMoves().empty(),
              "从已将被死的 FEN 读入后不应有合法走法");
    }
    {
        Board board = redStalematedBoard();
        ChessGame decided = ChessGame::fromFen(board.toFen() + " w");
        check(decided.status() == GameStatus::BlackWin,
              "从困毙 FEN 读入应直接判黑方胜");
        check(decided.endReason() == EndReason::Stalemate,
              "从困毙 FEN 读入结束原因应为困毙");
        check(decided.legalMoves().empty(),
              "从困毙 FEN 读入后不应有合法走法");
    }
}

void testMalformedFen() {
    const std::string good = Board::standard().toFen();
    check(fenThrowsInvalidArgument(""), "空 FEN 应抛出 invalid_argument");
    check(fenThrowsInvalidArgument(good), "缺少走子方的 FEN 应抛出 invalid_argument");
    check(fenThrowsInvalidArgument(good + " x"), "走子方不是 w/b 应抛出 invalid_argument");
    check(fenThrowsInvalidArgument(good + " W"), "大写走子方 W 应抛出 invalid_argument");
    check(fenThrowsInvalidArgument(good + " b extra"),
          "走子方后面有多余内容应抛出 invalid_argument");
    check(fenThrowsInvalidArgument(good + " w "),
          "走子方后面有空格应抛出 invalid_argument");
    check(fenThrowsInvalidArgument(good + " "), "空格后没有走子方应抛出 invalid_argument");
    check(fenThrowsInvalidArgument(" w"), "FEN 只有走子方应抛出 invalid_argument");
    check(fenThrowsInvalidArgument("rnbakabnr/9/1c5c1/p1p1p1p1p/9/9/"
                                   "P1P1P1P1P/1C5C1/9 w"),
          "只有 9 行的 FEN 应抛出 invalid_argument");
    check(fenThrowsInvalidArgument(good + "/9 w"),
          "多出一行的 FEN 应抛出 invalid_argument");
    check(fenThrowsInvalidArgument("rnbakabnr/9/1c5c1/p1p1p1p1/9/9/"
                                   "P1P1P1P1P/1C5C1/9/RNBAKABNR w"),
          "某一行只有 8 格的 FEN 应抛出 invalid_argument");
    check(fenThrowsInvalidArgument("rnbakabnr/9/1c5c1/p1p1p1p1p1/9/9/"
                                   "P1P1P1P1P/1C5C1/9/RNBAKABNR w"),
          "某一行超过 9 格的 FEN 应抛出 invalid_argument");
    check(fenThrowsInvalidArgument("rnbakabnr/9/1c5c1/p1p1p1p1p/9/9/"
                                   "P1P1P1P1P/1C5C1/9/RNBAKABNX w"),
          "含不认识的棋子字符的 FEN 应抛出 invalid_argument");
    check(fenThrowsInvalidArgument("rnbakabnr/9/1c5c1/p1p1p1p1p/9/9/"
                                   "P1P1P1P1P/1C5C1/9/RNBAKABN0 w"),
          "含非法数字 0 的 FEN 应抛出 invalid_argument");
}

}  // namespace

int main() {
    testOpening();
    testCheckmateAfterMove();
    testStalemate();
    testDecidedPositionConstruction();
    testUndoAfterCheckmate();
    testResign();
    testFenRoundTrip();
    testMalformedFen();

    if (failures == 0) {
        std::cout << "all passed\n";
    }
    return failures == 0 ? 0 : 1;
}

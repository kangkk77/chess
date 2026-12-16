// 负责人：成员 A（对局控制与历史记录的测试）
#include <iostream>
#include <vector>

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

// 递归统计 depth 层走法总数：depth 为 0 表示到达一个完整着法序列。
long countMoves(ChessGame& game, int depth) {
    if (depth == 0) {
        return 1;
    }
    long total = 0;
    for (const Move& move : game.legalMoves()) {
        game.makeMove(move);
        total += countMoves(game, depth - 1);
        game.undoMove();
    }
    return total;
}

void testOpening() {
    ChessGame game;
    check(game.sideToMove() == Side::Red, "开局应轮到红方");
    check(game.history().empty(), "开局历史记录应为空");
    check(game.legalMoves().size() == 44, "开局红方应有 44 步合法走法");
    check(!game.isInCheck(), "开局红方不应被将军");
    check(game.board().toFen() == Board::standard().toFen(),
          "开局棋盘 FEN 应等于标准开局 FEN");
}

void testMoveCount() {
    ChessGame game;
    check(countMoves(game, 1) == 44, "从开局出发 depth=1 应有 44 步");
    check(countMoves(game, 2) == 1920, "从开局出发 depth=2 应有 1920 步");
    check(countMoves(game, 3) == 79666, "从开局出发 depth=3 应有 79666 步");
    check(game.board().toFen() == Board::standard().toFen(),
          "统计走法后棋盘 FEN 应恢复为标准开局");
    check(game.sideToMove() == Side::Red, "统计走法后应轮到红方");
    check(game.history().empty(), "统计走法后历史记录应为空");
}

void testLegalMovesFrom() {
    ChessGame game;
    check(game.legalMovesFrom(Position{9, 1}).size() == 2,
          "开局 (9,1) 的红马应有 2 步合法走法");
    check(game.legalMovesFrom(Position{7, 1}).size() == 12,
          "开局 (7,1) 的红炮应有 12 步合法走法");
    check(game.legalMovesFrom(Position{5, 0}).empty(),
          "空格 (5,0) 应返回空走法列表");
    check(game.legalMovesFrom(Position{0, 1}).empty(),
          "红方回合不能走黑马 (0,1)");
    check(game.legalMovesFrom(Position{-1, 0}).empty(),
          "越界坐标 (-1,0) 应返回空走法列表");
}

void testIllegalMovesRejected() {
    ChessGame game;
    const std::string fen = game.board().toFen();

    check(!game.makeMove(Move{Position{0, 1}, Position{2, 2}}),
          "红方回合不能走黑马 (0,1)->(2,2)");
    check(!game.makeMove(Move{Position{5, 0}, Position{4, 0}}),
          "不能从空格 (5,0) 走子");
    check(!game.makeMove(Move{Position{9, 0}, Position{5, 0}}),
          "车不能越过兵 (9,0)->(5,0)");
    check(!game.makeMove(Move{Position{9, 1}, Position{8, 1}}),
          "马不能直走 (9,1)->(8,1)");

    check(game.board().toFen() == fen, "非法走子被拒绝后 FEN 不应变化");
    check(game.sideToMove() == Side::Red, "非法走子被拒绝后仍应轮到红方");
    check(game.history().empty(), "非法走子被拒绝后历史记录仍应为空");
    check(!game.undoMove(), "开局没有历史时 undoMove 应返回 false");
}

void testSelfCheckRejected() {
    // 红车离开第 4 列会让黑车直攻红帅，因此不允许。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'R', 8, 4);
        put(board, 'r', 1, 4);
        put(board, 'k', 0, 3);
        ChessGame game(board, Side::Red);
        check(!game.makeMove(Move{Position{8, 4}, Position{8, 0}}),
              "车 (8,4)->(8,0) 会让红帅被将军，应不合法");
        check(game.makeMove(Move{Position{8, 4}, Position{5, 4}}),
              "车 (8,4)->(5,4) 挡住黑车，应合法");
    }
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'R', 8, 4);
        put(board, 'r', 1, 4);
        put(board, 'k', 0, 3);
        ChessGame game(board, Side::Red);
        check(game.makeMove(Move{Position{8, 4}, Position{1, 4}}),
              "车 (8,4)->(1,4) 吃黑车，应合法");
    }
    // 帅走到黑车攻击的列上会被将军，不允许。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'r', 2, 3);
        put(board, 'k', 0, 5);
        ChessGame game(board, Side::Red);
        check(!game.makeMove(Move{Position{9, 4}, Position{9, 3}}),
              "帅 (9,4)->(9,3) 会被黑车将军，应不合法");
        check(game.makeMove(Move{Position{9, 4}, Position{8, 4}}),
              "帅 (9,4)->(8,4) 安全，应合法");
    }
}

void testFacingGeneralsRejected() {
    // 红马是帅将之间唯一的挡子，走开就照面，因此无合法走法。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'N', 5, 4);
        put(board, 'k', 0, 4);
        ChessGame game(board, Side::Red);
        check(game.legalMovesFrom(Position{5, 4}).empty(),
              "挡在帅将之间的马不能走开，应无合法走法");
    }
    // 帅移到第 4 列会和黑将照面，不允许。
    {
        Board board;
        put(board, 'K', 9, 3);
        put(board, 'k', 0, 4);
        ChessGame game(board, Side::Red);
        check(!game.makeMove(Move{Position{9, 3}, Position{9, 4}}),
              "帅 (9,3)->(9,4) 会与黑将照面，应不合法");
        check(game.makeMove(Move{Position{9, 3}, Position{8, 3}}),
              "帅 (9,3)->(8,3) 不与黑将照面，应合法");
    }
}

void testHistoryAndCheck() {
    Board board;
    put(board, 'K', 9, 3);
    put(board, 'R', 9, 0);
    put(board, 'k', 0, 4);
    ChessGame game(board, Side::Red);
    Move move{Position{9, 0}, Position{0, 0}};
    check(game.makeMove(move), "车 (9,0)->(0,0) 应合法");
    check(game.history().size() == 1, "走一步后历史长度应为 1");
    if (!game.history().empty()) {
        const MoveRecord& record = game.history().back();
        check(record.move == move, "历史记录的 move 应正确");
        check(record.moved == PieceType::Chariot, "历史记录的 moved 应为 Chariot");
        check(!record.captured.has_value(), "未吃子时 captured 应为空");
        check(record.givesCheck, "车到 (0,0) 后应将军，givesCheck 为真");
        check(record.notation.empty(), "记谱为空时 notation 应为空字符串");
    }
    check(game.sideToMove() == Side::Black, "走一步后应轮到黑方");
    check(game.isInCheck(), "黑将应被将军");
}

void testUndoRestores() {
    ChessGame game;
    std::vector<std::string> fens;
    std::vector<Side> sides;
    fens.push_back(game.board().toFen());
    sides.push_back(game.sideToMove());

    check(game.makeMove(Move{Position{7, 7}, Position{7, 4}}),
          "红炮 (7,7)->(7,4) 应合法");
    fens.push_back(game.board().toFen());
    sides.push_back(game.sideToMove());

    check(game.makeMove(Move{Position{0, 7}, Position{2, 6}}),
          "黑马 (0,7)->(2,6) 应合法");
    fens.push_back(game.board().toFen());
    sides.push_back(game.sideToMove());

    check(game.makeMove(Move{Position{7, 4}, Position{3, 4}}),
          "红炮 (7,4)->(3,4) 吃黑卒应合法");
    check(game.history().size() == 3, "走三步后历史长度应为 3");
    if (!game.history().empty()) {
        const MoveRecord& record = game.history().back();
        check(record.captured.has_value() && record.captured.value() == PieceType::Soldier,
              "第三步吃掉的应是卒 Soldier");
    }

    for (int step = 2; step >= 0; --step) {
        check(game.undoMove(), "有历史记录时 undoMove 应返回 true");
        check(game.board().toFen() == fens[step], "悔棋后 FEN 应恢复到走这一步之前");
        check(game.sideToMove() == sides[step], "悔棋后轮到的方应与走这一步之前一致");
        if (step == 2) {
            const Piece* piece = game.board().pieceAt(Position{3, 4});
            check(piece != nullptr && piece->side() == Side::Black
                      && piece->type() == PieceType::Soldier,
                  "第一次悔棋后 (3,4) 上应恢复为黑卒");
        }
    }
    check(!game.undoMove(), "全部悔完后 undoMove 应返回 false");
}

void testLiveCountNoLeak() {
    const int baseline = Piece::liveCount();
    {
        ChessGame game;
        check(Piece::liveCount() == baseline + 32,
              "新建标准棋局后 liveCount 应多 32");
        check(game.makeMove(Move{Position{7, 7}, Position{7, 4}}), "第 1 步应合法");
        check(game.makeMove(Move{Position{0, 7}, Position{2, 6}}), "第 2 步应合法");
        check(game.makeMove(Move{Position{7, 4}, Position{3, 4}}), "第 3 步应合法");
        check(Piece::liveCount() == baseline + 31,
              "吃子后棋局中应有 31 个棋子");

        ChessGame copy = game;
        check(Piece::liveCount() == baseline + 62,
              "复制棋局后 liveCount 应再增加 31，共多 62");
        check(copy.undoMove(), "复制棋局悔棋应成功");
        check(Piece::liveCount() == baseline + 63,
              "复制棋局悔棋恢复被吃棋子后 liveCount 应多 63");
        check(game.history().size() == 3, "原棋局历史应仍为 3 步");

        game.legalMoves();
        check(Piece::liveCount() == baseline + 63,
              "调用 legalMoves() 不应改变 liveCount");
    }
    check(Piece::liveCount() == baseline, "离开作用域后 liveCount 应恢复原值");
}

void testBlackStarts() {
    ChessGame game(Board::standard(), Side::Black);
    check(game.sideToMove() == Side::Black, "指定黑方先走时应轮到黑方");
    std::vector<Move> moves = game.legalMoves();
    check(moves.size() == 44, "黑方先走时也应有 44 种合法走法");
    for (const Move& move : moves) {
        const Piece* piece = game.board().pieceAt(move.from);
        check(piece != nullptr && piece->side() == Side::Black,
              "黑方回合的每步走法起点都应是黑子");
    }
}

}  // namespace

int main() {
    testOpening();
    testMoveCount();
    testLegalMovesFrom();
    testIllegalMovesRejected();
    testSelfCheckRejected();
    testFacingGeneralsRejected();
    testHistoryAndCheck();
    testUndoRestores();
    testLiveCountNoLeak();
    testBlackStarts();

    if (failures == 0) {
        std::cout << "all passed\n";
    }
    return failures == 0 ? 0 : 1;
}

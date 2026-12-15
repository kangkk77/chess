// 负责人：成员 A（棋盘的测试）
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "core/Board.h"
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

// 数一数棋盘上一共有多少个棋子。
int countPieces(const Board& board) {
    int count = 0;
    for (int row = 0; row < BOARD_ROWS; ++row) {
        for (int col = 0; col < BOARD_COLS; ++col) {
            if (board.pieceAt(Position{row, col}) != nullptr) {
                ++count;
            }
        }
    }
    return count;
}

// 检查某一格是不是指定阵营、指定种类的棋子。
bool isPieceAt(const Board& board, Position pos, PieceType type, Side side) {
    const Piece* piece = board.pieceAt(pos);
    if (piece == nullptr) {
        return false;
    }
    return piece->type() == type && piece->side() == side;
}

// 这个 FEN 是不是会抛 std::invalid_argument。
bool fenThrowsInvalidArgument(const std::string& fen) {
    try {
        Board board = Board::fromFen(fen);
        return false;
    } catch (const std::invalid_argument&) {
        return true;
    } catch (...) {
        return false;
    }
}

// 往越界位置放子是不是会抛 std::out_of_range。
bool placeThrowsOutOfRange(Board& board, Position pos) {
    try {
        board.placePiece(pos, PieceFactory::create(PieceType::General, Side::Red));
        return false;
    } catch (const std::out_of_range&) {
        return true;
    } catch (...) {
        return false;
    }
}

// 从空位置走子是不是会抛 std::invalid_argument。
bool moveThrowsInvalidArgument(Board& board, const Move& move) {
    try {
        board.movePiece(move);
        return false;
    } catch (const std::invalid_argument&) {
        return true;
    } catch (...) {
        return false;
    }
}

}  // namespace

int main() {
    const int base = Piece::liveCount();
    const std::string standardFen =
        "rnbakabnr/9/1c5c1/p1p1p1p1p/9/9/P1P1P1P1P/1C5C1/9/RNBAKABNR";

    // 1. 空棋盘
    {
        Board board;
        check(countPieces(board) == 0, "empty board has no pieces");
        check(board.isEmpty(Position{0, 0}), "isEmpty returns true on an empty cell");
        check(!board.isEmpty(Position{-1, 0}), "isEmpty returns false off the board");
        check(board.pieceAt(Position{10, 0}) == nullptr, "pieceAt returns nullptr off board");
        check(board.toFen() == "9/9/9/9/9/9/9/9/9/9", "empty board fen is correct");
        check(Piece::liveCount() == base, "liveCount is unchanged for an empty board");
    }
    check(Piece::liveCount() == base, "liveCount is back to baseline after empty board");

    // 2. 放子、走子、吃子
    {
        Board board;
        std::unique_ptr<Piece> redGeneral =
            PieceFactory::create(PieceType::General, Side::Red);
        std::unique_ptr<Piece> blackChariot =
            PieceFactory::create(PieceType::Chariot, Side::Black);
        board.placePiece(Position{9, 4}, std::move(redGeneral));
        board.placePiece(Position{5, 4}, std::move(blackChariot));
        check(Piece::liveCount() == base + 2, "liveCount is base + 2 after placing two pieces");
        check(isPieceAt(board, Position{9, 4}, PieceType::General, Side::Red),
              "red general is at 9,4");
        check(isPieceAt(board, Position{5, 4}, PieceType::Chariot, Side::Black),
              "black chariot is at 5,4");

        std::unique_ptr<Piece> captured =
            board.movePiece(Move{Position{5, 4}, Position{9, 4}});
        check(captured != nullptr, "movePiece returns the captured piece");
        check(captured != nullptr && captured->type() == PieceType::General &&
                  captured->side() == Side::Red,
              "captured piece is the red general");
        check(board.isEmpty(Position{5, 4}), "start square is empty after movePiece");
        check(isPieceAt(board, Position{9, 4}, PieceType::Chariot, Side::Black),
              "destination has the moved black chariot");
        check(Piece::liveCount() == base + 2,
              "liveCount still includes the captured piece while held");
        captured.reset();
        check(Piece::liveCount() == base + 1,
              "liveCount drops by one after the captured piece is released");

        std::unique_ptr<Piece> noCapture =
            board.movePiece(Move{Position{9, 4}, Position{8, 4}});
        check(noCapture == nullptr, "movePiece returns nullptr when nothing is captured");
        check(board.isEmpty(Position{9, 4}), "old square is empty after second move");
        check(isPieceAt(board, Position{8, 4}, PieceType::Chariot, Side::Black),
              "destination has the piece after second move");
        check(Piece::liveCount() == base + 1,
              "liveCount is unchanged by a non-capturing move");

        std::unique_ptr<Piece> taken = board.takePiece(Position{8, 4});
        check(taken != nullptr, "takePiece returns the piece");
        check(board.isEmpty(Position{8, 4}), "cell is empty after takePiece");
        check(Piece::liveCount() == base + 1,
              "liveCount includes the taken piece while it is held");
        taken.reset();
        check(Piece::liveCount() == base,
              "liveCount returns to baseline after releasing the taken piece");
        check(board.takePiece(Position{8, 4}) == nullptr,
              "takePiece on an empty cell returns nullptr");

        check(placeThrowsOutOfRange(board, Position{10, 0}),
              "placePiece throws out_of_range off the board");
        check(Piece::liveCount() == base, "liveCount is unchanged after out_of_range");
        check(moveThrowsInvalidArgument(board, Move{Position{0, 0}, Position{0, 1}}),
              "movePiece throws invalid_argument from an empty square");
        check(Piece::liveCount() == base, "liveCount is unchanged after invalid_argument");
    }
    check(Piece::liveCount() == base, "liveCount is back to baseline after test 2");

    // 3. 标准开局
    {
        Board board = Board::standard();
        check(countPieces(board) == 32, "standard board has 32 pieces");
        check(Piece::liveCount() == base + 32, "standard board adds 32 to liveCount");
        check(board.toFen() == standardFen, "standard board fen is correct");
        check(isPieceAt(board, Position{9, 4}, PieceType::General, Side::Red),
              "red general is at 9,4 in standard board");
        check(isPieceAt(board, Position{0, 4}, PieceType::General, Side::Black),
              "black general is at 0,4 in standard board");
        check(isPieceAt(board, Position{0, 0}, PieceType::Chariot, Side::Black),
              "black chariot is at 0,0 in standard board");
        check(isPieceAt(board, Position{7, 1}, PieceType::Cannon, Side::Red),
              "red cannon is at 7,1 in standard board");
        check(isPieceAt(board, Position{3, 8}, PieceType::Soldier, Side::Black),
              "black soldier is at 3,8 in standard board");
    }
    check(Piece::liveCount() == base, "liveCount is back to baseline after test 3");

    // 4. 深拷贝
    {
        Board original = Board::standard();
        Board copy(original);
        check(Piece::liveCount() == base + 64, "copy adds another 32 pieces");
        check(countPieces(original) == 32, "original still has 32 pieces");
        check(countPieces(copy) == 32, "copy has 32 pieces");

        const Piece* originalGeneral = original.pieceAt(Position{9, 4});
        const Piece* copyGeneral = copy.pieceAt(Position{9, 4});
        check(originalGeneral != nullptr && copyGeneral != nullptr,
              "both boards have a piece at 9,4");
        check(originalGeneral != copyGeneral, "copied piece is a different object");

        const std::string originalFen = original.toFen();
        copy.movePiece(Move{Position{7, 1}, Position{7, 4}});
        check(original.toFen() == originalFen, "moving the copy leaves original fen unchanged");
        check(copy.toFen() != originalFen, "moving the copy changes the copy fen");
        check(isPieceAt(copy, Position{7, 4}, PieceType::Cannon, Side::Red),
              "copy has the moved red cannon at 7,4");
        check(original.isEmpty(Position{7, 4}), "original still has 7,4 empty");
        check(Piece::liveCount() == base + 64, "move on copy does not change liveCount");
    }
    check(Piece::liveCount() == base, "liveCount is back to baseline after test 4");

    // 5. 拷贝赋值
    {
        Board standard = Board::standard();
        Board other;
        other = standard;
        check(other.toFen() == standard.toFen(), "copy assignment gives the same fen");
        check(countPieces(other) == 32, "copy assignment gives 32 pieces");
        check(Piece::liveCount() == base + 64, "copy assignment adds 32 pieces");

        other = standard;
        check(other.toFen() == standard.toFen(), "second copy assignment keeps the fen");
        check(countPieces(other) == 32, "second copy assignment keeps 32 pieces");
        check(Piece::liveCount() == base + 64,
              "second copy assignment does not keep old pieces");

        const std::string fenBefore = other.toFen();
        Board& same = other;
        other = same;
        check(other.toFen() == fenBefore, "self assignment keeps the fen");
        check(countPieces(other) == 32, "self assignment keeps 32 pieces");
        check(Piece::liveCount() == base + 64, "self assignment does not change liveCount");
    }
    check(Piece::liveCount() == base, "liveCount is back to baseline after test 5");

    // 6. 移动构造和移动赋值
    {
        Board source = Board::standard();
        Board moved(std::move(source));
        check(Piece::liveCount() == base + 32, "move construction does not copy pieces");
        check(countPieces(moved) == 32, "moved-to board has 32 pieces");
        check(countPieces(source) == 0, "moved-from board has 0 pieces");
        check(moved.toFen() == standardFen, "moved-to board has the standard fen");
    }
    check(Piece::liveCount() == base, "liveCount is back to baseline after move construction");

    {
        Board source = Board::standard();
        Board target;
        target = std::move(source);
        check(Piece::liveCount() == base + 32, "move assignment does not copy pieces");
        check(countPieces(target) == 32, "move-assigned board has 32 pieces");
        check(countPieces(source) == 0, "move-assigned-from board has 0 pieces");
        check(target.toFen() == standardFen, "move-assigned board has the standard fen");
    }
    check(Piece::liveCount() == base, "liveCount is back to baseline after move assignment");

    // 7. FEN 来回转换
    {
        const std::string fen = "4k4/4a4/9/9/2b6/6P2/9/4C4/4A4/3AK4";
        Board board = Board::fromFen(fen);
        check(board.toFen() == fen, "fromFen then toFen gives the original fen");
        check(countPieces(board) == 8, "this fen has 8 pieces");
    }
    check(Piece::liveCount() == base, "liveCount is back to baseline after test 7");

    // 8. 格式错误的 FEN 都抛 std::invalid_argument
    {
        check(fenThrowsInvalidArgument(""), "empty fen throws invalid_argument");
        check(fenThrowsInvalidArgument("9/9/9/9/9/9/9/9/9"),
              "fen with 9 rows throws invalid_argument");
        check(fenThrowsInvalidArgument("9/9/9/9/9/9/9/9/9/9/9"),
              "fen with 11 rows throws invalid_argument");
        check(fenThrowsInvalidArgument("rnbakabnrr/9/9/9/9/9/9/9/9/9"),
              "fen with 10 pieces in a row throws invalid_argument");
        check(fenThrowsInvalidArgument("91/9/9/9/9/9/9/9/9/9"),
              "fen with row wider than 9 throws invalid_argument");
        check(fenThrowsInvalidArgument("8/9/9/9/9/9/9/9/9/9"),
              "fen with row narrower than 9 throws invalid_argument");
        check(fenThrowsInvalidArgument("x8/9/9/9/9/9/9/9/9/9"),
              "fen with an unknown letter throws invalid_argument");
        check(fenThrowsInvalidArgument(standardFen + "/"),
              "fen with trailing slash throws invalid_argument");
        check(fenThrowsInvalidArgument(standardFen + " w"),
              "fen with extra side-to-move field throws invalid_argument");
        check(Piece::liveCount() == base,
              "liveCount is back to baseline after all failed fens");
    }
    check(Piece::liveCount() == base, "liveCount is back to baseline at the end");

    if (failures == 0) {
        std::cout << "all passed\n";
    }
    return failures == 0 ? 0 : 1;
}

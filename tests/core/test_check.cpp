// 负责人：成员 A（将军与帅将照面的测试）
#include <iostream>

#include "core/Board.h"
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

void testFindGeneral() {
    // 标准开局：红帅在 (9,4)，黑将在 (0,4)。
    {
        Board board = Board::standard();
        check(board.findGeneral(Side::Red) == Position{9, 4},
              "标准开局红帅应在 9,4");
        check(board.findGeneral(Side::Black) == Position{0, 4},
              "标准开局黑将应在 0,4");
    }

    // 帅和将不在原位时也能找到。
    {
        Board board;
        put(board, 'K', 8, 4);
        put(board, 'k', 1, 4);
        check(board.findGeneral(Side::Red) == Position{8, 4},
              "红帅不在原位时也能找到");
        check(board.findGeneral(Side::Black) == Position{1, 4},
              "黑将不在原位时也能找到");
    }

    // 空棋盘找不到帅和将，返回无效坐标。
    {
        Board board;
        check(!board.findGeneral(Side::Red).isValid(),
              "空棋盘上红帅找不到，应返回无效坐标");
        check(!board.findGeneral(Side::Black).isValid(),
              "空棋盘上黑将找不到，应返回无效坐标");
    }

    // 只有一方有帅时，另一方找不到。
    {
        Board board;
        put(board, 'K', 9, 4);
        check(!board.findGeneral(Side::Black).isValid(),
              "棋盘上没有黑将时应返回无效坐标");
    }
}

void testIsAttackedBy() {
    // 车在同一列没有挡子时能吃到，中间挡一个子就吃不到。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'r', 7, 4);
        check(board.isAttackedBy(Position{9, 4}, Side::Black),
              "黑车在同一列中间无挡子时应能攻击到红帅");
        check(!board.isAttackedBy(Position{9, 4}, Side::Red),
              "同一局面用错 attacker 阵营应返回 false");
    }
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'r', 7, 4);
        put(board, 'P', 8, 4);
        check(!board.isAttackedBy(Position{9, 4}, Side::Black),
              "车和帅中间挡一个子时车不能攻击到帅");
    }

    // 马能吃到日字位置，蹩马腿后吃不到。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'n', 7, 3);
        check(board.isAttackedBy(Position{9, 4}, Side::Black),
              "黑马在日字位置且马腿为空时应能攻击到红帅");
    }
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'n', 7, 3);
        put(board, 'P', 8, 3);
        check(!board.isAttackedBy(Position{9, 4}, Side::Black),
              "马腿被蹩时黑马不能攻击到红帅");
    }

    // 炮没有炮架吃不到，隔一个炮架能吃，隔两个子吃不到。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'c', 6, 4);
        check(!board.isAttackedBy(Position{9, 4}, Side::Black),
              "炮和帅之间没有炮架时不能攻击到帅");
    }
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'c', 6, 4);
        put(board, 'p', 7, 4);                   // 攻击方自己的卒当炮架
        check(board.isAttackedBy(Position{9, 4}, Side::Black),
              "炮架是攻击方自己的子时炮能攻击到帅");
    }
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'c', 6, 4);
        put(board, 'P', 7, 4);                   // 被攻击方自己的兵当炮架
        check(board.isAttackedBy(Position{9, 4}, Side::Black),
              "炮架是被攻击方的子时炮也能攻击到帅");
    }
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'c', 6, 4);
        put(board, 'p', 7, 4);
        put(board, 'A', 8, 4);                   // 红仕：不会自己攻击帅，只当第二个子
        check(!board.isAttackedBy(Position{9, 4}, Side::Black),
              "炮和帅之间隔两个子时不能攻击到帅");
    }
}

void testIsInCheck() {
    // 标准开局双方都没有被将军。
    {
        Board board = Board::standard();
        check(!board.isInCheck(Side::Red), "标准开局红方没有被将军");
        check(!board.isInCheck(Side::Black), "标准开局黑方没有被将军");
    }

    // 车将军，同时只有被将军的一方返回 true。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'k', 0, 3);
        put(board, 'r', 7, 4);
        check(board.isInCheck(Side::Red), "黑车直线攻击红帅时红方被将军");
        check(!board.isInCheck(Side::Black), "只有红方被将军时黑方应返回 false");
    }

    // 马将军，蹩马腿不算将军。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'k', 0, 3);
        put(board, 'n', 7, 3);
        check(board.isInCheck(Side::Red), "黑马走日字攻击红帅时红方被将军");
    }
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'k', 0, 3);
        put(board, 'n', 7, 3);
        put(board, 'P', 8, 3);
        check(!board.isInCheck(Side::Red), "马腿被蹩时不算将军");
    }

    // 炮将军。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'k', 0, 3);
        put(board, 'c', 6, 4);
        put(board, 'p', 7, 4);
        check(board.isInCheck(Side::Red), "黑炮隔一个炮架攻击红帅时红方被将军");
    }

    // 过河卒将军；卒在帅身后不能后退，不算将军。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'k', 0, 3);
        put(board, 'p', 8, 4);
        check(board.isInCheck(Side::Red), "过河黑卒向前攻击红帅时红方被将军");
    }
    {
        Board board;
        put(board, 'K', 8, 4);
        put(board, 'k', 0, 3);
        put(board, 'p', 8, 3);                   // 过河黑卒在帅的左边
        check(board.isInCheck(Side::Red), "过河黑卒横着攻击红帅时红方被将军");
    }
    {
        Board board;
        put(board, 'K', 8, 4);
        put(board, 'k', 0, 3);
        put(board, 'p', 9, 4);
        check(!board.isInCheck(Side::Red), "黑卒在帅身后不能后退，不算将军");
    }

    // 棋盘上没有帅时返回 false。
    {
        Board board;
        put(board, 'k', 0, 3);
        put(board, 'r', 7, 4);
        check(!board.isInCheck(Side::Red), "棋盘上没有红帅时 isInCheck 应返回 false");
    }
}

void testFacingGenerals() {
    // 帅和将在同一列且中间全空，双方都算被将军，但不算普通攻击。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'k', 0, 4);
        check(board.isInCheck(Side::Red), "帅将照面时红方被将军");
        check(board.isInCheck(Side::Black), "帅将照面时黑方被将军");
        check(!board.isAttackedBy(Position{9, 4}, Side::Black),
              "帅将照面不算普通攻击，isAttackedBy 应返回 false");
    }

    // 帅将中间放一个子后不再照面。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'k', 0, 4);
        put(board, 'P', 5, 4);
        check(!board.isInCheck(Side::Red), "帅将中间有子挡住时红方不被将军");
        check(!board.isInCheck(Side::Black), "帅将中间有子挡住时黑方不被将军");
    }

    // 帅将不在同一列不算照面。
    {
        Board board;
        put(board, 'K', 9, 4);
        put(board, 'k', 0, 3);
        check(!board.isInCheck(Side::Red), "帅将不在同一列时红方不被将军");
        check(!board.isInCheck(Side::Black), "帅将不在同一列时黑方不被将军");
    }

    // 帅和将都离开底线，仍在同一列且中间全空也算照面。
    {
        Board board;
        put(board, 'K', 8, 4);
        put(board, 'k', 1, 4);
        check(board.isInCheck(Side::Red), "帅将离开底线后同列照面，红方被将军");
        check(board.isInCheck(Side::Black), "帅将离开底线后同列照面，黑方被将军");
        check(!board.isAttackedBy(Position{8, 4}, Side::Black),
              "离开底线的帅将照面也不算普通攻击");
    }
}

}  // namespace

int main() {
    testFindGeneral();
    testIsAttackedBy();
    testIsInCheck();
    testFacingGenerals();

    if (failures == 0) {
        std::cout << "all passed\n";
    }
    return failures == 0 ? 0 : 1;
}

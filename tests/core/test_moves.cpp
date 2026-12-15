// 负责人：成员 A（棋子走法的测试）
#include <algorithm>
#include <iostream>
#include <vector>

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

// 在棋盘上摆一个棋子：fenChar 是 FEN 字母，大写红方，小写黑方。
void put(Board& board, char fenChar, int row, int col) {
    board.placePiece(Position{row, col}, PieceFactory::fromFenChar(fenChar));
}

// 取某个棋子的候选落点。
std::vector<Position> movesOf(const Board& board, Position from) {
    return board.pieceAt(from)->candidateMoves(board, from);
}

// 候选落点里是否包含 pos，不要求顺序。
bool hasMove(const std::vector<Position>& moves, Position pos) {
    return std::find(moves.begin(), moves.end(), pos) != moves.end();
}

void testGeneral() {
    // 帅在九宫中心：上下左右各一格，共 4 步。
    {
        Board board;
        put(board, 'K', 8, 4);
        std::vector<Position> moves = movesOf(board, Position{8, 4});
        check(moves.size() == 4, "帅在九宫中心应有 4 个落点");
        check(hasMove(moves, Position{7, 4}), "帅在九宫中心可以向上走一格");
        check(hasMove(moves, Position{9, 4}), "帅在九宫中心可以向下走一格");
        check(hasMove(moves, Position{8, 3}), "帅在九宫中心可以向左走一格");
        check(hasMove(moves, Position{8, 5}), "帅在九宫中心可以向右走一格");
    }

    // 帅在九宫角上：只能走九宫内的两格，不能出九宫也不能斜走。
    {
        Board board;
        put(board, 'K', 9, 3);
        std::vector<Position> moves = movesOf(board, Position{9, 3});
        check(moves.size() == 2, "帅在九宫角上应有 2 个落点");
        check(hasMove(moves, Position{8, 3}), "帅在九宫角上可以向上走一格");
        check(hasMove(moves, Position{9, 4}), "帅在九宫角上可以向右走一格");
        check(!hasMove(moves, Position{9, 2}), "帅不能走出九宫");
        check(!hasMove(moves, Position{8, 4}), "帅不能斜着走");
    }

    // 黑将在黑方九宫内同样是横竖一格。
    {
        Board board;
        put(board, 'k', 1, 4);
        std::vector<Position> moves = movesOf(board, Position{1, 4});
        check(moves.size() == 4, "黑将在九宫中心应有 4 个落点");
        check(hasMove(moves, Position{0, 4}), "黑将可以向上走一格");
        check(hasMove(moves, Position{2, 4}), "黑将可以向下走一格");
        check(hasMove(moves, Position{1, 3}), "黑将可以向左走一格");
        check(hasMove(moves, Position{1, 5}), "黑将可以向右走一格");
        check(!hasMove(moves, Position{3, 4}), "黑将不能走出黑方九宫");
    }
}

void testAdvisor() {
    // 仕在九宫中心：四个斜方向各一格。
    {
        Board board;
        put(board, 'A', 8, 4);
        std::vector<Position> moves = movesOf(board, Position{8, 4});
        check(moves.size() == 4, "仕在九宫中心应有 4 个落点");
        check(hasMove(moves, Position{7, 3}), "仕在九宫中心可以向左上走");
        check(hasMove(moves, Position{7, 5}), "仕在九宫中心可以向右上走");
        check(hasMove(moves, Position{9, 3}), "仕在九宫中心可以向左下走");
        check(hasMove(moves, Position{9, 5}), "仕在九宫中心可以向右下走");
    }

    // 仕在九宫角上：只有一个斜方向能留在九宫内。
    {
        Board board;
        put(board, 'A', 9, 3);
        std::vector<Position> moves = movesOf(board, Position{9, 3});
        check(moves.size() == 1, "仕在九宫角上应有 1 个落点");
        check(hasMove(moves, Position{8, 4}), "仕在九宫角上只能斜走到九宫中心");
        check(!hasMove(moves, Position{8, 2}), "仕不能斜着走出九宫");
        check(!hasMove(moves, Position{9, 4}), "仕不能横着走");
    }
}

void testElephant() {
    // 相在空旷处：四个田字方向都能走。
    {
        Board board;
        put(board, 'B', 7, 4);
        std::vector<Position> moves = movesOf(board, Position{7, 4});
        check(moves.size() == 4, "相在空旷处应有 4 个落点");
        check(hasMove(moves, Position{5, 2}), "相可以向左上走田字");
        check(hasMove(moves, Position{5, 6}), "相可以向右上走田字");
        check(hasMove(moves, Position{9, 2}), "相可以向左下走田字");
        check(hasMove(moves, Position{9, 6}), "相可以向右下走田字");
    }

    // 象眼被堵住时，该方向不能走。
    {
        Board board;
        put(board, 'B', 7, 4);
        put(board, 'p', 6, 3);
        std::vector<Position> moves = movesOf(board, Position{7, 4});
        check(moves.size() == 3, "塞住一个象眼后相应少一个落点");
        check(!hasMove(moves, Position{5, 2}), "象眼被塞住时不能向被堵的方向走");
        check(hasMove(moves, Position{5, 6}), "象眼没被堵的方向仍然能走");
        check(hasMove(moves, Position{9, 2}), "其余象眼空的方向仍然能走");
        check(hasMove(moves, Position{9, 6}), "下方象眼空的方向仍然能走");
    }

    // 红相在河边：过河的两个落点不能走。
    {
        Board board;
        put(board, 'B', 5, 2);
        std::vector<Position> moves = movesOf(board, Position{5, 2});
        check(moves.size() == 2, "河边的红相应只有 2 个落点");
        check(hasMove(moves, Position{7, 0}), "河边的红相可以退回本方棋盘");
        check(hasMove(moves, Position{7, 4}), "河边的红相可以向前方本方一侧走");
        check(!hasMove(moves, Position{3, 0}), "红相不能过河到黑方一侧");
        check(!hasMove(moves, Position{3, 4}), "红相不能过河到黑方一侧");
    }

    // 黑象同样斜走田字，也不能过河。
    {
        Board board;
        put(board, 'b', 2, 4);
        std::vector<Position> moves = movesOf(board, Position{2, 4});
        check(moves.size() == 4, "黑象在空旷处应有 4 个落点");
        check(hasMove(moves, Position{0, 2}), "黑象可以向左上走田字");
        check(hasMove(moves, Position{0, 6}), "黑象可以向右上走田字");
        check(hasMove(moves, Position{4, 2}), "黑象可以向左下走田字");
        check(hasMove(moves, Position{4, 6}), "黑象可以向右下走田字");
    }
    {
        Board board;
        put(board, 'b', 4, 2);
        std::vector<Position> moves = movesOf(board, Position{4, 2});
        check(moves.size() == 2, "河边的黑象应只有 2 个落点");
        check(!hasMove(moves, Position{6, 0}), "黑象不能过河到红方一侧");
        check(!hasMove(moves, Position{6, 4}), "黑象不能过河到红方一侧");
    }
}

void testHorse() {
    // 马在空旷处：八个日字方向都能走。
    {
        Board board;
        put(board, 'N', 4, 4);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 8, "马在空旷处应有 8 个落点");
        check(hasMove(moves, Position{2, 3}), "马可以向左上走日字");
        check(hasMove(moves, Position{2, 5}), "马可以向右上走日字");
        check(hasMove(moves, Position{3, 2}), "马可以向左上偏左走日字");
        check(hasMove(moves, Position{3, 6}), "马可以向右上偏右走日字");
        check(hasMove(moves, Position{5, 2}), "马可以向左下偏左走日字");
        check(hasMove(moves, Position{5, 6}), "马可以向右下偏右走日字");
        check(hasMove(moves, Position{6, 3}), "马可以向左下走日字");
        check(hasMove(moves, Position{6, 5}), "马可以向右下走日字");
    }

    // 蹩马腿：马腿被堵住会少两个落点。
    {
        Board board;
        put(board, 'N', 4, 4);
        put(board, 'P', 3, 4);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 6, "向上蹩马腿后应少 2 个落点");
        check(!hasMove(moves, Position{2, 3}), "马腿被堵时不能向左上走日字");
        check(!hasMove(moves, Position{2, 5}), "马腿被堵时不能向右上走日字");
        check(hasMove(moves, Position{3, 2}), "其他方向没有被蹩时仍然能走");
    }

    // 马在棋盘角上：只有两个日字落点。
    {
        Board board;
        put(board, 'N', 0, 0);
        std::vector<Position> moves = movesOf(board, Position{0, 0});
        check(moves.size() == 2, "马在棋盘角上应有 2 个落点");
        check(hasMove(moves, Position{1, 2}), "角上的马可以向右下走日字");
        check(hasMove(moves, Position{2, 1}), "角上的马可以向下右走日字");
    }

    // 马可以吃对方棋子，不能落到自己的棋子上。
    {
        Board board;
        put(board, 'N', 4, 4);
        put(board, 'p', 2, 3);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 8, "马吃对方棋子时该落点仍然算一步");
        check(hasMove(moves, Position{2, 3}), "马可以落到对方棋子所在的格子");
    }
    {
        Board board;
        put(board, 'N', 4, 4);
        put(board, 'P', 2, 3);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 7, "马不能落到自己的棋子上");
        check(!hasMove(moves, Position{2, 3}), "自己的棋子所在格不在马的落点里");
    }
}

void testChariot() {
    // 车在空盘中央：四个方向所有格子共 17 步。
    {
        Board board;
        put(board, 'R', 4, 4);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 17, "车在空盘中央应有 17 个落点");
        check(hasMove(moves, Position{0, 4}), "车可以走到最上面一行");
        check(hasMove(moves, Position{9, 4}), "车可以走到最下面一行");
        check(hasMove(moves, Position{4, 0}), "车可以走到最左边一列");
        check(hasMove(moves, Position{4, 8}), "车可以走到最右边一列");
        check(!hasMove(moves, Position{4, 4}), "车不能停在原地");
    }

    // 车被自己的子挡住：挡住的位置和它后面的格子都不能走。
    {
        Board board;
        put(board, 'R', 4, 4);
        put(board, 'P', 4, 2);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 14, "车被自己的子挡住时应少 3 个落点");
        check(hasMove(moves, Position{4, 3}), "车可以走到自己的子前面一格");
        check(!hasMove(moves, Position{4, 2}), "车不能落到自己的棋子上");
        check(!hasMove(moves, Position{4, 1}), "车不能越过自己的棋子");
        check(!hasMove(moves, Position{4, 0}), "车不能越过自己的棋子走到更远");
    }

    // 车能吃对方的子，但吃掉它后不能再越过它。
    {
        Board board;
        put(board, 'R', 4, 4);
        put(board, 'p', 4, 2);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 15, "车遇到对方棋子时该方向只多出吃子这一步");
        check(hasMove(moves, Position{4, 3}), "车可以走到对方棋子前面一格");
        check(hasMove(moves, Position{4, 2}), "车可以吃掉对方的棋子");
        check(!hasMove(moves, Position{4, 1}), "车不能越过对方棋子");
        check(!hasMove(moves, Position{4, 0}), "车不能越过对方棋子走到更远");
    }
}

void testCannon() {
    // 炮在空盘中央：没有炮架时走法和车一样，共 17 步。
    {
        Board board;
        put(board, 'C', 4, 4);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 17, "炮在空盘中央应有 17 个落点");
        check(hasMove(moves, Position{0, 4}), "炮没有炮架时可以走到最上面一行");
        check(hasMove(moves, Position{9, 4}), "炮没有炮架时可以走到最下面一行");
        check(hasMove(moves, Position{4, 0}), "炮没有炮架时可以走到最左边一列");
        check(hasMove(moves, Position{4, 8}), "炮没有炮架时可以走到最右边一列");
    }

    // 炮隔一个子能吃后面的对方棋子，但不能停在前面的空格上。
    {
        Board board;
        put(board, 'C', 4, 4);
        put(board, 'p', 4, 2);
        put(board, 'r', 4, 0);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 15, "炮隔一个炮架吃子时应有 15 个落点");
        check(hasMove(moves, Position{4, 3}), "炮可以走到炮架前面的空格");
        check(hasMove(moves, Position{4, 0}), "炮可以隔一个炮架吃掉对方棋子");
        check(!hasMove(moves, Position{4, 2}), "炮不能直接吃掉第一个棋子（炮架）");
        check(!hasMove(moves, Position{4, 1}), "炮架后面的空格不能停");
    }

    // 紧挨着的子作为炮架时不能吃它，后面没有子也没有落点。
    {
        Board board;
        put(board, 'C', 4, 4);
        put(board, 'p', 4, 3);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 13, "炮紧挨着对方的子时这个方向没有落点");
        check(!hasMove(moves, Position{4, 3}), "紧挨着的子不能直接吃");
        check(!hasMove(moves, Position{4, 2}), "炮架后面的空格不能停");
    }

    // 炮越过炮架后，后面的空格不能停。
    {
        Board board;
        put(board, 'C', 4, 4);
        put(board, 'p', 4, 2);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 14, "炮架后面没有目标时只有炮架前的一格可走");
        check(hasMove(moves, Position{4, 3}), "炮可以走到炮架前面一格");
        check(!hasMove(moves, Position{4, 1}), "炮架后面的空格不能停");
        check(!hasMove(moves, Position{4, 0}), "炮架后面的空格不能停");
    }

    // 炮和目标之间隔着两个子时不能吃目标。
    {
        Board board;
        put(board, 'C', 4, 4);
        put(board, 'p', 4, 2);
        put(board, 'p', 4, 1);
        put(board, 'r', 4, 0);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 15, "炮隔一个炮架只能吃到炮架后的第一个子");
        check(hasMove(moves, Position{4, 1}), "炮可以吃掉炮架后的第一个棋子");
        check(!hasMove(moves, Position{4, 0}),
              "炮不能越过炮架后的第一个子吃第二个子");
    }

    // 炮架后是自己的子时不能吃它。
    {
        Board board;
        put(board, 'C', 4, 4);
        put(board, 'P', 4, 2);
        put(board, 'P', 4, 0);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 14, "炮架后是自己的子时该子不能被吃");
        check(hasMove(moves, Position{4, 3}), "炮可以走到炮架前面一格");
        check(!hasMove(moves, Position{4, 2}), "炮不能直接吃炮架");
        check(!hasMove(moves, Position{4, 0}), "炮不能吃炮架后的自己的子");
    }

    // 炮架是自己的子也可以，能隔着自己的子吃对方棋子。
    {
        Board board;
        put(board, 'C', 4, 4);
        put(board, 'P', 4, 2);
        put(board, 'p', 4, 0);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 15, "自己的子当炮架也能隔子吃对方棋子");
        check(hasMove(moves, Position{4, 3}), "炮可以走到炮架前面一格");
        check(hasMove(moves, Position{4, 0}), "炮可以隔着自己的子吃对方棋子");
        check(!hasMove(moves, Position{4, 2}), "炮不能直接吃自己的炮架");
        check(!hasMove(moves, Position{4, 1}), "炮架后面的空格不能停");
    }
}

void testSoldier() {
    // 红兵没过河：只能向前走一格，不能后退，也不能左右走。
    {
        Board board;
        put(board, 'P', 6, 4);
        std::vector<Position> moves = movesOf(board, Position{6, 4});
        check(moves.size() == 1, "红兵没过河只能向前走 1 步");
        check(hasMove(moves, Position{5, 4}), "红兵向前是 row 减小一格");
        check(!hasMove(moves, Position{6, 3}), "红兵没过河不能向左走");
        check(!hasMove(moves, Position{6, 5}), "红兵没过河不能向右走");
        check(!hasMove(moves, Position{7, 4}), "红兵不能后退");
    }

    // 红兵过河：能向前和左右各走一格，共 3 步，仍然不能后退。
    {
        Board board;
        put(board, 'P', 4, 4);
        std::vector<Position> moves = movesOf(board, Position{4, 4});
        check(moves.size() == 3, "红兵过河后应有 3 个落点");
        check(hasMove(moves, Position{3, 4}), "红兵过河后仍然可以向前走");
        check(hasMove(moves, Position{4, 3}), "红兵过河后可以向左走");
        check(hasMove(moves, Position{4, 5}), "红兵过河后可以向右走");
        check(!hasMove(moves, Position{5, 4}), "红兵过河后也不能后退");
    }

    // 红兵到底线：向前出界，只能左右走。
    {
        Board board;
        put(board, 'P', 0, 4);
        std::vector<Position> moves = movesOf(board, Position{0, 4});
        check(moves.size() == 2, "红兵到底线后应只有左右 2 个落点");
        check(hasMove(moves, Position{0, 3}), "到底线的红兵可以向左走");
        check(hasMove(moves, Position{0, 5}), "到底线的红兵可以向右走");
        check(!hasMove(moves, Position{-1, 4}), "到底线的红兵不能再向前走");
    }

    // 红兵在边线：左右走时不能出界。
    {
        Board board;
        put(board, 'P', 4, 0);
        std::vector<Position> moves = movesOf(board, Position{4, 0});
        check(moves.size() == 2, "边线上的红兵不应生成出界落点");
        check(hasMove(moves, Position{3, 0}), "边线上的红兵可以向前走");
        check(hasMove(moves, Position{4, 1}), "边线上的红兵可以向棋盘内走");
        check(!hasMove(moves, Position{4, -1}), "红兵不能向左走出棋盘");
    }

    // 黑卒没过河：只能向 row 增大的方向走一格。
    {
        Board board;
        put(board, 'p', 3, 4);
        std::vector<Position> moves = movesOf(board, Position{3, 4});
        check(moves.size() == 1, "黑卒没过河只能向前走 1 步");
        check(hasMove(moves, Position{4, 4}), "黑卒向前是 row 增大一格");
        check(!hasMove(moves, Position{3, 3}), "黑卒没过河不能向左走");
        check(!hasMove(moves, Position{3, 5}), "黑卒没过河不能向右走");
        check(!hasMove(moves, Position{2, 4}), "黑卒不能后退");
    }

    // 黑卒过河：能向前和左右各走一格，共 3 步。
    {
        Board board;
        put(board, 'p', 5, 4);
        std::vector<Position> moves = movesOf(board, Position{5, 4});
        check(moves.size() == 3, "黑卒过河后应有 3 个落点");
        check(hasMove(moves, Position{6, 4}), "黑卒过河后仍然可以向前走");
        check(hasMove(moves, Position{5, 3}), "黑卒过河后可以向左走");
        check(hasMove(moves, Position{5, 5}), "黑卒过河后可以向右走");
        check(!hasMove(moves, Position{4, 4}), "黑卒过河后也不能后退");
    }
}

void testStandardOpening() {
    Board board = Board::standard();
    int redCount = 0;
    int blackCount = 0;
    for (int row = 0; row < BOARD_ROWS; ++row) {
        for (int col = 0; col < BOARD_COLS; ++col) {
            Position pos{row, col};
            const Piece* piece = board.pieceAt(pos);
            if (piece == nullptr) {
                continue;
            }
            std::vector<Position> moves = piece->candidateMoves(board, pos);
            if (piece->side() == Side::Red) {
                redCount += static_cast<int>(moves.size());
            } else {
                blackCount += static_cast<int>(moves.size());
            }
        }
    }
    check(redCount == 44, "标准开局红方所有棋子的候选落点总数为 44");
    check(blackCount == 44, "标准开局黑方所有棋子的候选落点总数为 44");
}

}  // namespace

int main() {
    testGeneral();
    testAdvisor();
    testElephant();
    testHorse();
    testChariot();
    testCannon();
    testSoldier();
    testStandardOpening();

    if (failures == 0) {
        std::cout << "all passed\n";
    }
    return failures == 0 ? 0 : 1;
}

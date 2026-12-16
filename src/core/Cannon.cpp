// 负责人：成员 A（棋子：炮）
#include "Cannon.h"
#include <vector>
#include "Board.h"

// 基类 Piece 保存阵营并维护存活计数，这里只需要把阵营传给基类。
Cannon::Cannon(Side side) : Piece(side) {}

PieceType Cannon::type() const {
    return PieceType::Cannon;
}

std::string Cannon::name() const {
    return "炮";
}

int Cannon::value() const {
    return 400;
}

// 规则：炮沿横竖四个方向直线移动，吃子时必须隔一个炮架。
std::vector<Position> Cannon::candidateMoves(const Board& board, Position from) const {
    std::vector<Position> moves;
    const Offset directions[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (const Offset& direction : directions) {
        bool jumped = false; // 是否已经越过炮架
        Position to = from + direction;
        while (to.isValid()) {
            if (!jumped) {
                if (board.isEmpty(to)) {
                    // 没越过炮架时，空格可以直接走
                    moves.emplace_back(to);
                } else {
                    // 第一个棋子是炮架，不能吃，标记已越过
                    jumped = true;
                }
            } else {
                if (!board.isEmpty(to)) {
                    // 越过炮架后碰到的第一个棋子可以吃，之后停止
                    if (canLandOn(board, to)) {
                        moves.emplace_back(to);
                    }
                    break;
                }
            }
            to = to + direction;
        }
    }
    return moves;
}

// 用拷贝构造创建同阵营的新对象；Piece 的拷贝构造会让存活计数加一。
std::unique_ptr<Piece> Cannon::clone() const {
    return std::make_unique<Cannon>(*this);
}
// 负责人：成员 A（棋子：车）
#include "Chariot.h"
#include <vector>
#include "Board.h"

// 基类 Piece 保存阵营并维护存活计数，这里只需要把阵营传给基类。
Chariot::Chariot(Side side) : Piece(side) {}

PieceType Chariot::type() const {
    return PieceType::Chariot;
}

std::string Chariot::name() const {
    return "车";
}

int Chariot::value() const {
    return 900;
}

// 规则：车沿横竖四个方向直线移动，遇到第一个棋子后停止。
std::vector<Position> Chariot::candidateMoves(const Board& board, Position from) const {
    std::vector<Position> moves;
    const Offset directions[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (const Offset& direction : directions) {
        Position to = from + direction;
        while (to.isValid()) {
            if (board.isEmpty(to)) {
                // 空格可以走，继续向前看
                moves.emplace_back(to);
            } else {
                // 碰到棋子：能吃的加进结果，然后停止这个方向
                if (canLandOn(board, to)) {
                    moves.emplace_back(to);
                }
                break;
            }
            to = to + direction;
        }
    }
    return moves;
}

// 用拷贝构造创建同阵营的新对象；Piece 的拷贝构造会让存活计数加一。
std::unique_ptr<Piece> Chariot::clone() const {
    return std::make_unique<Chariot>(*this);
}
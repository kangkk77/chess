// 负责人：成员 A（棋子：相/象）
#include "Elephant.h"
#include <vector>
#include "Board.h"
#include "Rules.h"

// 基类 Piece 保存阵营并维护存活计数，这里只需要把阵营传给基类。
Elephant::Elephant(Side side) : Piece(side) {}

PieceType Elephant::type() const {
    return PieceType::Elephant;
}

std::string Elephant::name() const {
    return side() == Side::Red ? "相" : "象";
}

int Elephant::value() const {
    return 200;
}

// 规则：相/象斜走两格（田字），不能过河，且象眼不能被堵。
std::vector<Position> Elephant::candidateMoves(const Board& board, Position from) const {
    std::vector<Position> moves;
    const Offset steps[4] = {{-2, -2}, {-2, 2}, {2, -2}, {2, 2}};
    const Offset eyes[4] = {{-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
    for (int i = 0; i < 4; ++i) {
        Position to = from + steps[i];
        // 落点必须没出界且不能是自己的棋子
        if (!canLandOn(board, to)) {
            continue;
        }
        // 落点已经过河的不行
        if (rules::hasCrossedRiver(to, side())) {
            continue;
        }
        // 象眼不空说明被塞象眼，不能走
        Position eye = from + eyes[i];
        if (!board.isEmpty(eye)) {
            continue;
        }
        moves.emplace_back(to);
    }
    return moves;
}

// 用拷贝构造创建同阵营的新对象；Piece 的拷贝构造会让存活计数加一。
std::unique_ptr<Piece> Elephant::clone() const {
    return std::make_unique<Elephant>(*this);
}
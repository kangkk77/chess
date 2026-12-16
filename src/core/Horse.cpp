// 负责人：成员 A（棋子：马）
#include "Horse.h"
#include <vector>
#include "Board.h"

// 基类 Piece 保存阵营并维护存活计数，这里只需要把阵营传给基类。
Horse::Horse(Side side) : Piece(side) {}

PieceType Horse::type() const {
    return PieceType::Horse;
}

std::string Horse::name() const {
    return "马";
}

int Horse::value() const {
    return 400;
}

// 规则：马走日字，马腿被蹩时不能走。
std::vector<Position> Horse::candidateMoves(const Board& board, Position from) const {
    std::vector<Position> moves;
    const Offset jumps[8] = {
        {-2, -1}, {-2, 1}, {-1, -2}, {-1, 2},
        {1, -2}, {1, 2}, {2, -1}, {2, 1}
    };
    const Offset legs[8] = {
        {-1, 0}, {-1, 0}, {0, -1}, {0, 1},
        {0, -1}, {0, 1}, {1, 0}, {1, 0}
    };
    for (int i = 0; i < 8; ++i) {
        Position to = from + jumps[i];
        Position leg = from + legs[i];
        // 落点可以落，且马腿位置必须为空
        if (canLandOn(board, to) && board.isEmpty(leg)) {
            moves.emplace_back(to);
        }
    }
    return moves;
}

// 用拷贝构造创建同阵营的新对象；Piece 的拷贝构造会让存活计数加一。
std::unique_ptr<Piece> Horse::clone() const {
    return std::make_unique<Horse>(*this);
}
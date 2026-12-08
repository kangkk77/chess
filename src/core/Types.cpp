// 负责人：成员 A（基础类型：阵营、棋子种类、坐标、走法）
#include "Types.h"
#include <ostream>
Side opposite(Side side) {
    if(side == Side::Red) return Side::Black;
    return Side::Red;
}

bool Position::isValid() const {
    return row >= 0 && row < BOARD_ROWS && col >= 0 && col < BOARD_COLS;
}

// 这里的 == 比的是两个 int（C++ 自带的比较），不是在调用自己。
bool Position::operator==(const Position& other) const {
    return row == other.row && col == other.col;
}

// 复用上面的 ==，判断逻辑只写一份。
bool Position::operator!=(const Position& other) const {
    return !(*this == other);
}

Position operator+(const Position& pos, const Offset& offset) {
    return Position{pos.row + offset.dRow, pos.col + offset.dCol};
}

Move::Move(Position from, Position to) : from(from), to(to) {}

// 这里的 == 比的是两个 Position，调用的是上面写好的 Position::operator==。
bool Move::operator==(const Move& other) const {
    return from == other.from && to == other.to;
}

bool Move::operator!=(const Move& other) const {
    return !(*this == other);
}

// ICCS 坐标：列 a~i 对应 col 0~8；行号从红方底线数起，所以是 9 - row。
std::ostream& operator<<(std::ostream& os, const Move& move) {
    const Position ends[2] = {move.from, move.to};
    for (const Position& pos : ends) {
        os << static_cast<char>('a' + pos.col) << (BOARD_ROWS - 1 - pos.row);
    }
    return os;
}

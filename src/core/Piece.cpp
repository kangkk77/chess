// 负责人：成员 A（棋子基类与存活计数）
#include "Piece.h"
#include "Board.h"
// 静态成员必须在 .cpp 里定义一次，所有棋子对象共用这个计数器。
int Piece::liveCount_ = 0;

// 新构造的棋子让存活计数加一。
Piece::Piece(Side side) : side_(side) {
    liveCount_ ++ ;
}

// 拷贝出来的棋子也是一个新的存活对象，所以计数同样加一。
Piece::Piece(const Piece& other) : side_(other.side_) {
    liveCount_ ++ ;
}

// 棋子销毁时把存活计数减一。
Piece::~Piece() {
    liveCount_ -- ;
}

Side Piece::side() const {
    return side_;
}

int Piece::liveCount() {
    return liveCount_;
}

// 落点必须先在棋盘内；空格可落，有棋子时只有对方棋子可落。
bool Piece::canLandOn(const Board& board,Position to) const {
    if(!to.isValid()) {
        return false;
    }
    const Piece* target = board.pieceAt(to);
    if(target == nullptr) {
        return true;
    }
    return target->side()!=side();
}
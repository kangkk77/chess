#include "Piece.h"
#include "Board.h"
int Piece::liveCount_ = 0;

Piece::Piece(Side side) : side_(side) {
    liveCount_ ++ ;
}

Piece::Piece(const Piece& other) : side_(other.side_) {
    liveCount_ ++ ;
}

Piece::~Piece() {
    liveCount_ -- ;
}

Side Piece::side() const {
    return side_;
}

int Piece::liveCount() {
    return liveCount_;
}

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
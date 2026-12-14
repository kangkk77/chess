#include "Piece.h"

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
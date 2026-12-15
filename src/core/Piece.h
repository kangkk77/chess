#pragma once
#include<memory>
#include<string>
#include<vector>
#include "Types.h"


class Board;

class Piece {
public:
    explicit Piece(Side side);
    virtual ~Piece();
    Piece(const Piece& other);
    Piece& operator=(const Piece& other) = delete;
    Side side() const;

    virtual PieceType type() const = 0;
    virtual std::string name() const = 0;
    virtual int value() const = 0;
    virtual std::vector<Position> candidateMoves(const Board& board, Position from) const = 0;
    virtual std::unique_ptr<Piece> clone() const = 0;
    static int liveCount();
protected:
    //这个棋子能不能落到格子 to 上
    bool canLandOn(const Board& board, Position to) const;
private:
    Side side_;
    static int liveCount_; 
};
#pragma once
#include <array>
#include <memory>
#include <string>
#include "Piece.h"
#include "Types.h"

class Board {
public:
    Board();                                    // 空棋盘
    static Board standard();                    // 标准开局
    Board(const Board& other);                  // 深拷贝：逐个调用 clone()
    Board& operator=(const Board& other);
    Board(Board&& other) noexcept;
    Board& operator=(Board&& other) noexcept;
    ~Board();
    const Piece* pieceAt(Position pos) const;
    bool isEmpty(Position pos) const;
    void placePiece(Position pos, std::unique_ptr<Piece> piece);
    std::unique_ptr<Piece> takePiece(Position pos);
    std::unique_ptr<Piece> movePiece(const Move& move);
    Position findGeneral (Side side) const;
    bool isAttackedBy (Position pos,Side attacker) const;
    bool isInCheck(Side side) const;
    std::string toFen() const;
    static Board fromFen(const std::string& fen);

private:
    void copyFrom(const Board& other);
    void moveFrom(Board& other);
    std::array<std::array<std::unique_ptr<Piece>, BOARD_COLS>, BOARD_ROWS> cells_;
};
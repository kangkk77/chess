#include "ChessGame.h"
#include <algorithm>
#include <memory>
#include "PieceFactory.h"

ChessGame::ChessGame():board_(Board::standard()),sideToMove_(Side::Red){}

ChessGame::ChessGame(const Board& board,Side sideToMove)
: board_(board),sideToMove_(sideToMove){}

const Board& ChessGame::board() const {
    return board_;
}

Side ChessGame::sideToMove() const {
    return sideToMove_;
}

const std::vector<MoveRecord>& ChessGame::history() const {
    return history_;
}

std::vector<Move> ChessGame::legalMovesFrom(Position from) const {
    std::vector<Move> moves;
    const Piece* piece = board_.pieceAt(from);
    if(piece == nullptr || piece->side()!=sideToMove_) {
        return moves;
    }
    std::vector<Position> targets = piece->candidateMoves(board_,from);
    for(Position to:targets) {
        Move move(from,to);
        if(!wouldBeInCheck(move)) {
            moves.emplace_back(from,to);
        }
    }
    return moves;
}

std::vector<Move> ChessGame::legalMoves() const {
    std::vector<Move> moves;
    for(int row=0;row<BOARD_ROWS;row++) {
        for(int col=0;col<BOARD_COLS;col++) {
            std::vector<Move> fromHere = legalMovesFrom(Position{row,col});
            moves.insert(moves.end(),fromHere.begin(),fromHere.end());
        }
    }
    return moves;
}

bool ChessGame::isLegal(const Move& move) const {
    const Piece* piece = board_.pieceAt(move.from);
    if(piece == nullptr||piece -> side()!=sideToMove_) {
        return false;
    }
    std::vector<Position> targets = piece->candidateMoves(board_,move.from);
    if(std::find(targets.begin(),targets.end(),move.to)==targets.end()) {
        return false;
    }
    return !wouldBeInCheck(move);
}

bool ChessGame::makeMove(const Move& move) {
    if (!isLegal(move)) {
        return false;
    }
    MoveRecord record;
    record.move = move;
    record.moved = board_.pieceAt(move.from)->type();
    std::unique_ptr<Piece> captured = board_.movePiece(move);
    if (captured != nullptr) {
        record.captured = captured->type();
    }
    sideToMove_ = opposite(sideToMove_);
    record.givesCheck = board_.isInCheck(sideToMove_);
    history_.push_back(record);
    return true;
}

bool ChessGame::undoMove() {
    if (history_.empty()) {
        return false;
    }
    const MoveRecord& last = history_.back();
    board_.movePiece(Move(last.move.to, last.move.from));
    sideToMove_ = opposite(sideToMove_);
    if (last.captured.has_value()) {
        board_.placePiece(last.move.to,
                          PieceFactory::create(last.captured.value(), opposite(sideToMove_)));
    }
    history_.pop_back();
    return true;
}

bool ChessGame::isInCheck() const {
    return board_.isInCheck(sideToMove_);
}

bool ChessGame::wouldBeInCheck(const Move& move) const {
    Board copy = board_;         
    copy.movePiece(move);                      
    return copy.isInCheck(sideToMove_);
}
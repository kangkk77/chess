#include "ChessGame.h"
#include <algorithm>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include "PieceFactory.h"

ChessGame::ChessGame() : board_(Board::standard()),
sideToMove_(Side :: Red) {
    updateStatus();
}

ChessGame::ChessGame(const Board& board,Side sideToMove)
: board_(board),sideToMove_(sideToMove){
    updateStatus();
}
ChessGame ChessGame::fromFen(const std::string& fen) {
    std::size_t space = fen.find(' ');
    if (space == std::string::npos) {
        throw std::invalid_argument("FEN 格式错误：缺少轮到谁走");
    }
    std::string boardPart = fen.substr(0, space);
    std::string sidePart = fen.substr(space + 1);
    Side side = Side::Red;
    if (sidePart == "w") {
        side = Side::Red;
    } else if (sidePart == "b") {
        side = Side::Black;
    } else {
        throw std::invalid_argument("FEN 格式错误：轮到谁走只能是 w 或 b");
    }
    return ChessGame(Board::fromFen(boardPart), side);
}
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
    if (status_ != GameStatus::Playing) {
        return false;
    }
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
    updateStatus();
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
    status_ = GameStatus::Playing;
    endReason_ = EndReason::None;
    return true;
}

bool ChessGame::isInCheck() const {
    return board_.isInCheck(sideToMove_);
}

GameStatus ChessGame::status() const {
    return status_;
}
EndReason ChessGame::endReason() const {
    return endReason_;
}
void ChessGame::resign(Side side) {
    if (status_ != GameStatus::Playing) {
        return;
    }
    if (side == Side::Red) {
        status_ = GameStatus::BlackWin;
    } else {
        status_ = GameStatus::RedWin;
    }
    endReason_ = EndReason::Resign;
}

std::string ChessGame::toFen() const {
    if (sideToMove_ == Side::Red) {
        return board_.toFen() + " w";
    }
    return board_.toFen() + " b";
}

bool ChessGame::wouldBeInCheck(const Move& move) const {
    Board copy = board_;         
    copy.movePiece(move);                      
    return copy.isInCheck(sideToMove_);
}
bool ChessGame::hasLegalMove() const {
    for (int row = 0; row < BOARD_ROWS; ++row) {
        for (int col = 0; col < BOARD_COLS; ++col) {
            Position from{row, col};
            const Piece* piece = board_.pieceAt(from);
            if (piece == nullptr || piece->side() != sideToMove_) {
                continue;
            }
            std::vector<Position> targets = piece->candidateMoves(board_, from);
            bool found = std::any_of(targets.begin(), targets.end(), [&](Position to) {
                return !wouldBeInCheck(Move(from, to));
            });
            if (found) {
                return true;
            }
        }
    }
    return false;
}

void ChessGame::updateStatus() {
    if (hasLegalMove()) {
        status_ = GameStatus::Playing;
        endReason_ = EndReason::None;
        return;
    }
    if (sideToMove_ == Side::Red) {
        status_ = GameStatus::BlackWin;
    } else {
        status_ = GameStatus::RedWin;
    }
    if (isInCheck()) {
        endReason_ = EndReason::Checkmate;
    } else {
        endReason_ = EndReason::Stalemate;
    }
}
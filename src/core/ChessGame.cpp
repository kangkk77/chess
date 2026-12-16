// 负责人：成员 A（对局控制：走子、悔棋、胜负判定、认输和 FEN）
#include "ChessGame.h"
#include <algorithm>
#include <cstddef>
#include <memory>
#include <stdexcept>
#include "PieceFactory.h"

// 默认构造：标准开局、红方先走，然后统一调用 updateStatus() 初始化状态。
ChessGame::ChessGame() : board_(Board::standard()),
sideToMove_(Side :: Red) {
    updateStatus();
}

// 用给定棋盘和走子方构造；即使传入的是一个已经分出胜负的局面，也会在这里判出来。
ChessGame::ChessGame(const Board& board,Side sideToMove)
: board_(board),sideToMove_(sideToMove){
    updateStatus();
}
// FEN 格式为“棋盘部分 走子方”：空格前交给 Board::fromFen()，空格后只能是 w 或 b。
// 缺少空格或走子方非法时抛 std::invalid_argument，其他棋盘格式错误由 Board::fromFen() 抛出。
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

// 先检查起点有没有当前走子方的棋子；再用 wouldBeInCheck() 过滤送将的走法。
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

// 合法性分三层：起点必须是己方棋子、落点必须在候选走法里、走后不能让自己被将军。
// 注意这里不检查 status_，已结束的对局由 makeMove() 拦截。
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

// 已经认输或被将死/困毙时不能再走子；不合法走法也直接返回 false。
bool ChessGame::makeMove(const Move& move) {
    if (status_ != GameStatus::Playing) {
        return false;
    }
    if (!isLegal(move)) {
        return false;
    }
    // 在走子前记录走动棋子的种类，因为走完后起点会变空。
    MoveRecord record;
    record.move = move;
    record.moved = board_.pieceAt(move.from)->type();
    std::unique_ptr<Piece> captured = board_.movePiece(move);
    if (captured != nullptr) {
        record.captured = captured->type();
    }
    // 先换边，再检查新走子方（也就是对手）是否被将军，这样 givesCheck 记录的是对手。
    sideToMove_ = opposite(sideToMove_);
    record.givesCheck = board_.isInCheck(sideToMove_);
    history_.push_back(record);
    // 走完后可能是将死或困毙，必须重新计算对局状态。
    updateStatus();
    return true;
}

// 悔棋按最后一条记录倒着做：先把棋子从终点移回起点，再换边走子方，最后恢复被吃的棋子。
// 悔棋会把状态强制恢复为进行中，所以认输或分出胜负后都能靠悔棋撤回。
bool ChessGame::undoMove() {
    if (history_.empty()) {
        return false;
    }
    const MoveRecord& last = history_.back();
    board_.movePiece(Move(last.move.to, last.move.from));
    // 换边后 sideToMove_ 是刚才走棋的一方，被吃的棋子属于对方，所以阵营要取反。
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
// 只有对局还在进行时认输才生效；对局结束后再认输不会改变原来的结果。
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

// Board::toFen() 只输出棋盘摆放，这里补上走子方：红方写 w、黑方写 b。
std::string ChessGame::toFen() const {
    if (sideToMove_ == Side::Red) {
        return board_.toFen() + " w";
    }
    return board_.toFen() + " b";
}

// Board 的拷贝构造会深拷贝所有棋子，在副本上走子不会影响真实棋盘。
// 走完后检查 sideToMove_（还没换边，即原走子方）是否被将军。
bool ChessGame::wouldBeInCheck(const Move& move) const {
    Board copy = board_;         
    copy.movePiece(move);                      
    return copy.isInCheck(sideToMove_);
}
// 遍历当前走子方的每个棋子，用 any_of 判断是否至少有一个候选落点不走成送将。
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

// 有合法走法就对局继续；没有合法走法时，轮到走的一方输。
// 此时若被将军就是将死，没被将军就是困毙（中国象棋困毙也判负）。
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
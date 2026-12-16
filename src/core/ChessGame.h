// 负责人：成员 A（对局控制：走子、悔棋、胜负判定、认输和 FEN）
#pragma once

#include <optional>
#include <string>
#include <vector>
#include "Board.h"
#include "Types.h"

// 一步棋的历史记录，供悔棋和界面显示使用。
struct MoveRecord {
    Move move;                              // 这步棋的起点和终点
    PieceType moved;                        // 走动的棋子种类
    std::optional<PieceType> captured;      // 被吃棋子种类；没吃子时为空
    bool givesCheck = false;                // 走完这步后是否将军了对方
};

// 对局控制器：管理一个棋盘、轮到谁走、走棋历史、对局状态和结束原因。
// 负责判断合法走法、执行走子、悔棋、认输以及胜负（将死/困毙/认输）判定。
class ChessGame {
public:
    // 创建标准开局：红方先走，历史为空，并立即算出当前状态。
    ChessGame();
    // 用指定棋盘和走子方创建对局，并立即调用 updateStatus()。
    // 如果传入的已经是无合法走法的局面，构造完就能直接判出胜负。
    ChessGame(const Board& board,Side sideToMove);
    // 从 FEN 还原对局：先是棋盘摆放部分，空格后跟走子方 w（红）或 b（黑）。
    // 格式错误时抛 std::invalid_argument；读回后历史为空，并立即判定胜负状态。
    static ChessGame fromFen(const std::string& fen);
    // 返回当前棋盘（只读引用）。
    const Board& board() const;
    // 返回当前轮到走棋的一方。
    Side sideToMove() const;
    // 返回从旧到新的走棋历史（只读引用）。
    const std::vector<MoveRecord>& history() const;
    // 生成当前走子方的所有合法走法；已过滤走后自己被将军的走法。
    // 不判断对局是否已结束，只有 makeMove() 会拒绝结束后走棋。
    std::vector<Move> legalMoves() const;
    // 生成当前走子方从 from 出发的所有合法走法。
    // from 越界、为空或是对方棋子时返回空列表。
    std::vector<Move> legalMovesFrom(Position from) const;
    // 判断 move 是否符合走法和不能送将的规则；不判断对局是否已结束。
    bool isLegal(const Move& move) const;
    // 执行一步棋：对局已结束或 move 不合法时返回 false 且不改变局面。
    // 成功时记录历史、换边、更新状态并返回 true。
    bool makeMove(const Move& move);
    // 悔一步棋：历史为空时返回 false。
    // 成功时恢复棋盘、走子方和被吃棋子，并把状态重置为进行中、原因置 None。
    bool undoMove();
    // 判断当前轮到走棋的一方是否被将军。
    bool isInCheck() const;
    // 返回对局状态：进行中、红方胜或黑方胜。
    GameStatus status() const;
    // 返回结束原因：None、将死、困毙或认输。
    EndReason endReason() const;
    // 指定一方认输：认输方判负，结束原因为 Resign。
    // 对局已经结束时调用不起作用。
    void resign(Side side);
    // 输出对局 FEN：棋盘摆放部分加空格和走子方标记 w（红）或 b（黑）。
    std::string toFen() const;
private:
    // 在棋盘副本上模拟走 move，判断走完后当前走子方是否会被将军（不会改动真实棋盘）。
    bool wouldBeInCheck(const Move& move) const;
    // 判断当前走子方是否至少有一招合法走法，用于区分将死/困毙和对局进行中。
    bool hasLegalMove() const;
    // 根据当前局面重新计算 status_ 和 endReason_：有合法走法则进行中，否则判负。
    void updateStatus();
    // 当前棋盘（各格子的棋子由 Board 管理）。
    Board board_;
    // 当前轮到走棋的一方。
    Side sideToMove_;
    // 走棋历史，用于悔棋；每走一步追加一条，悔棋弹出最后一条。
    std::vector<MoveRecord> history_;
    // 对局状态，由构造函数、makeMove()、undoMove()、resign() 和 updateStatus() 维护。
    GameStatus status_;
    // 结束原因，和 status_ 同步更新。
    EndReason endReason_;
};
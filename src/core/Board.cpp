// 负责人：成员 A（棋盘：格子、棋子管理、将军判断和 FEN 转换）
#include "Board.h"

#include <stdexcept>
#include <string>
#include <utility>
#include <algorithm>
#include <vector>
#include "PieceFactory.h"

// 默认构造：所有格子都是空的 unique_ptr（nullptr）。
Board::Board() {}

// 标准开局直接复用标准开局摆放的 FEN 来创建棋盘。
Board Board::standard() {
    // 标准开局的 FEN：第一段是黑方底线（第 0 行），最后一段是红方底线（第 9 行）
    return fromFen("rnbakabnr/9/1c5c1/p1p1p1p1p/9/9/P1P1P1P1P/1C5C1/9/RNBAKABNR");
}

// 拷贝构造：每个棋子都要 clone() 成新对象，不能只复制指针，否则两个棋盘会共用棋子。
Board::Board(const Board& other) {
    copyFrom(other);
}

// 拷贝赋值：先排除自己赋值给自己，否则会把自己的棋子清空。
Board& Board::operator=(const Board& other) {
    if (this != &other) {  // 自己赋值给自己时什么都不做
        copyFrom(other);
    }
    return *this;
}

// 移动构造：直接转移 unique_ptr 所有权，不复制棋子。
Board::Board(Board&& other) noexcept {
    moveFrom(other);
}

// 移动赋值：同样要防止自赋值，转移后 other 变为空棋盘。
Board& Board::operator=(Board&& other) noexcept {
    if (this != &other) {
        moveFrom(other);
    }
    return *this;
}

// unique_ptr 会自己释放棋子，析构函数里不用写任何东西
Board::~Board() {}

// copyFrom 会把每个格子重新赋值；unique_ptr 赋值时会自动释放当前棋盘原来的棋子。
void Board::copyFrom(const Board& other) {
    for (int row = 0; row < BOARD_ROWS; ++row) {
        for (int col = 0; col < BOARD_COLS; ++col) {
            if (other.cells_[row][col] != nullptr) {
                cells_[row][col] = other.cells_[row][col]->clone();  // 深拷贝
            } else {
                cells_[row][col] = nullptr;
            }
        }
    }
}
// std::move 把 unique_ptr 的所有权转给当前棋盘，other 对应格子会变成 nullptr。
void Board::moveFrom(Board& other) {
    for (int row = 0; row < BOARD_ROWS; ++row) {
        for (int col = 0; col < BOARD_COLS; ++col) {
            cells_[row][col] = std::move(other.cells_[row][col]);
        }
    }
}

// 越界坐标不抛异常，直接当作没有棋子返回 nullptr。
const Piece* Board::pieceAt(Position pos) const {
    if (!pos.isValid()) {
        return nullptr;
    }
    return cells_[pos.row][pos.col].get();
}

// 越界坐标不算空格，返回 false。
bool Board::isEmpty(Position pos) const {
    return pos.isValid() && cells_[pos.row][pos.col] == nullptr;
}

// 越界属于调用方参数错误，抛 std::out_of_range。
void Board::placePiece(Position pos, std::unique_ptr<Piece> piece) {
    if (!pos.isValid()) {
        throw std::out_of_range("Board::placePiece: 位置不在棋盘内");
    }
    cells_[pos.row][pos.col] = std::move(piece);
}

// 越界属于调用方参数错误，抛 std::out_of_range；空格时返回 nullptr。
std::unique_ptr<Piece> Board::takePiece(Position pos) {
    if (!pos.isValid()) {
        throw std::out_of_range("Board::takePiece: 位置不在棋盘内");
    }
    return std::move(cells_[pos.row][pos.col]);
}

// 先检查起点有没有棋子；终点原有棋子先取走作为返回值，再把起点棋子放过去。
std::unique_ptr<Piece> Board::movePiece(const Move& move) {
    if (pieceAt(move.from) == nullptr) {
        throw std::invalid_argument("Board::movePiece: 起点没有棋子");
    }
    std::unique_ptr<Piece> captured = takePiece(move.to);  // 终点原来的子（可能是空）
    placePiece(move.to, takePiece(move.from));
    return captured;
}
// 逐格扫描找指定阵营的帅/将；找不到时返回默认构造的无效位置。
Position Board::findGeneral (Side side) const {
    for(int row=0;row<BOARD_ROWS;row++) {
        for(int col=0;col<BOARD_COLS;col++) {
            const Piece* piece = cells_[row][col].get();
            if(piece!=nullptr && piece->type()== PieceType::General && piece->side()==side) {
                return Position{row,col};
            }
        }
    }
    return Position {};
}

// 遍历 attacker 一方的所有棋子，只要某一方的候选落点里包含 pos 就算被攻击。
// 特殊处理：将帅照面不算普通的“棋子攻击”，由 isInCheck() 单独判断。
bool Board::isAttackedBy (Position pos,Side attacker) const {
    for(int row=0;row<BOARD_ROWS;row++) {
        for(int col=0;col<BOARD_COLS;col++) {
            const Piece* piece = cells_[row][col].get();
            if(piece == nullptr || piece->side()!= attacker) continue;
            std::vector<Position> moves = piece->candidateMoves(*this, Position{row, col});
            if (std::find(moves.begin(), moves.end(), pos) != moves.end()) {
                return true;
            }
        }
    }
    return false;
}

// 被将军有两种情况：受到对方棋子攻击，或者双方将帅同列且中间没有任何棋子。
bool Board::isInCheck(Side side) const {
    Position general = findGeneral(side);
    if (!general.isValid()) {
        return false;
    }
    // 情况 1：帅被对方的某个子攻击
    if (isAttackedBy(general, opposite(side))) {
        return true;
    }
    // 情况 2：将帅照面。同一列时逐格扫描两将之间，有任意棋子挡住就不算照面。
    Position enemy = findGeneral(opposite(side));
    if (!enemy.isValid() || enemy.col != general.col) {
        return false;
    }
    int top = std::min(general.row, enemy.row);
    int bottom = std::max(general.row, enemy.row);
    for (int row = top + 1; row < bottom; ++row) {
        if (!isEmpty(Position{row, general.col})) {
            return false;
        }
    }
    return true;
}
// FEN 摆放部分：从第 0 行写到第 9 行，行与行之间用 '/' 隔开；
// 每行从左到右，棋子写字母，连续的空格写成数字。不包含走子方标记。
std::string Board::toFen() const {
    std::string fen;
    for (int row = 0; row < BOARD_ROWS; ++row) {
        int empty = 0;
        for (int col = 0; col < BOARD_COLS; ++col) {
            const Piece* piece = cells_[row][col].get();
            if (piece == nullptr) {
                ++empty;
            } else {
                if (empty > 0) {
                    fen += std::to_string(empty);
                    empty = 0;
                }
                fen += PieceFactory::toFenChar(*piece);
            }
        }
        if (empty > 0) {
            fen += std::to_string(empty);
        }
        if (row < BOARD_ROWS - 1) {
            fen += '/';
        }
    }
    return fen;
}
// 逐字符解析 FEN：'/' 表示换行且检查上一行是否正好 9 格；数字表示连续空格；
// 字母交给工厂创建棋子。遇到非法字符、越界或最终不是 10 行 9 列都抛 std::invalid_argument。
Board Board::fromFen(const std::string& fen) {
    Board board;
    int row = 0;
    int col = 0;
    for (char c : fen) {
        if (c == '/') {
            if (col != BOARD_COLS) {
                throw std::invalid_argument("FEN 格式错误：某一行不是 9 格");
            }
            ++row;
            col = 0;
        } else if (c >= '1' && c <= '9') {
            col += c - '0'; 
        } else {
            // 字母：在当前格放一个棋子
            std::unique_ptr<Piece> piece = PieceFactory::fromFenChar(c);
            Position pos{row, col};
            if (piece == nullptr || !pos.isValid()) {
                throw std::invalid_argument("FEN 格式错误：不认识的字符，或棋子超出棋盘");
            }
            board.placePiece(pos, std::move(piece));
            ++col;
        }
    }
    if (row != BOARD_ROWS - 1 || col != BOARD_COLS) {
        throw std::invalid_argument("FEN 格式错误：不是 10 行 9 列");
    }
    return board;
}
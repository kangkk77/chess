// 负责人：成员 A（棋子工厂：种类/阵营与具体派生类、FEN 字母的转换）
#pragma once
#include <memory>

#include "Piece.h"
#include "Types.h"

// 棋子工厂：全项目只有这里知道“棋子种类对应哪个具体派生类”。
// 负责按种类和阵营创建棋子，并在 FEN 字母和棋子对象之间转换。
class PieceFactory {
public:
    // 按种类和阵营创建对应的棋子派生类对象；种类不合法时返回 nullptr。
    static std::unique_ptr<Piece> create(PieceType type,Side side);
    // 按 FEN 字母创建棋子：大写红方、小写黑方（如 K 红帅、k 黑将）。
    // 不认识的字符返回 nullptr，交给 Board::fromFen() 报格式错误。
    static std::unique_ptr<Piece> fromFenChar(char c);
    // 把棋子转成 FEN 字母：红方大写、黑方小写。
    static char toFenChar(const Piece& piece);
};
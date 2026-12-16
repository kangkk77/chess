// 负责人：成员 A（棋子工厂：种类/阵营与具体派生类、FEN 字母的转换）
#include "PieceFactory.h"
#include "Advisor.h"
#include "Cannon.h"
#include "Chariot.h"
#include "Elephant.h"
#include "General.h"
#include "Horse.h"
#include "Soldier.h"

// 按种类创建对应派生类；工厂是唯一包含所有派生类头文件的地方。
std::unique_ptr<Piece> PieceFactory::create(PieceType type, Side side) {
    switch (type) {
    case PieceType::General:
        return std::make_unique<General>(side);
    case PieceType::Advisor:
        return std::make_unique<Advisor>(side);
    case PieceType::Elephant:
        return std::make_unique<Elephant>(side);
    case PieceType::Horse:
        return std::make_unique<Horse>(side);
    case PieceType::Chariot:
        return std::make_unique<Chariot>(side);
    case PieceType::Cannon:
        return std::make_unique<Cannon>(side);
    case PieceType::Soldier:
        return std::make_unique<Soldier>(side);
    }
    return nullptr;
}

// FEN 约定：大写字母是红方，小写字母是黑方；先把小写转成大写再统一查表。
std::unique_ptr<Piece> PieceFactory::fromFenChar(char c) {
    Side side = Side::Red;
    if (c >= 'a' && c <= 'z') {
        side = Side::Black;
        c = c - 'a' + 'A';
    }
    switch (c) {
    case 'K':
        return create(PieceType::General, side);
    case 'A':
        return create(PieceType::Advisor, side);
    case 'B':
        return create(PieceType::Elephant, side);
    case 'N':
        return create(PieceType::Horse, side);
    case 'R':
        return create(PieceType::Chariot, side);
    case 'C':
        return create(PieceType::Cannon, side);
    case 'P':
        return create(PieceType::Soldier, side);
    default:
        return nullptr;
    }
}
// 先按棋子种类取大写字母，再按黑方转成小写，保证红黑方 FEN 字母约定一致。
char PieceFactory::toFenChar(const Piece& piece) {
    char letter = ' ';
    switch (piece.type()) {
    case PieceType::General:
        letter = 'K';
        break;
    case PieceType::Advisor:
        letter = 'A';
        break;
    case PieceType::Elephant:
        letter = 'B';
        break;
    case PieceType::Horse:
        letter = 'N';
        break;
    case PieceType::Chariot:
        letter = 'R';
        break;
    case PieceType::Cannon:
        letter = 'C';
        break;
    case PieceType::Soldier:
        letter = 'P';
        break;
    }

    if (piece.side() == Side::Black) {
        letter = letter - 'A' + 'a';
    }
    return letter;
}
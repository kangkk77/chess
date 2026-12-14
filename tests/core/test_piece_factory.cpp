// 负责人：成员 A（棋子工厂的测试）
#include <iostream>
#include <memory>
#include <string>

#include "core/PieceFactory.h"
#include "core/Piece.h"
#include "core/Types.h"

namespace {

int failures = 0;

// 条件不成立就记一次失败，并打印是哪一条。
void check(bool ok, const char* what) {
    if (!ok) {
        ++failures;
        std::cerr << "FAILED: " << what << '\n';
    }
}

// 检查一种棋子的创建、名字、价值、clone 和 FEN 字母转换。
void checkPiece(PieceType type, Side side, const std::string& name, int value, char letter) {
    const int failuresBefore = failures;
    std::unique_ptr<Piece> piece = PieceFactory::create(type, side);
    check(piece != nullptr, "create() returns a non-null piece");
    if (!piece) {
        std::cerr << "  (above failures are for piece " << letter << ")\n";
        return;
    }
    check(piece->type() == type, "create() returns the expected type");
    check(piece->side() == side, "create() returns the expected side");
    check(piece->name() == name, "name() returns the expected character");
    check(piece->value() == value, "value() returns the expected value");
    check(PieceFactory::toFenChar(*piece) == letter, "toFenChar() returns the expected letter");

    std::unique_ptr<Piece> cloned = piece->clone();
    check(cloned != nullptr, "clone() returns a non-null pointer");
    check(cloned.get() != piece.get(), "clone() returns a different object");
    if (cloned) {
        check(cloned->type() == type, "clone() keeps the same type");
        check(cloned->side() == side, "clone() keeps the same side");
    }

    std::unique_ptr<Piece> fromLetter = PieceFactory::fromFenChar(letter);
    check(fromLetter != nullptr, "fromFenChar() returns a non-null piece");
    if (fromLetter) {
        check(fromLetter->type() == type, "fromFenChar() returns the expected type");
        check(fromLetter->side() == side, "fromFenChar() returns the expected side");
    }

    if (failures > failuresBefore) {
        std::cerr << "  (above failures are for piece " << letter << ")\n";
    }
}

}  // namespace

int main() {
    const int base = Piece::liveCount();

    // 红方 7 种棋子
    checkPiece(PieceType::General, Side::Red, "帅", 10000, 'K');
    checkPiece(PieceType::Advisor, Side::Red, "仕", 200, 'A');
    checkPiece(PieceType::Elephant, Side::Red, "相", 200, 'B');
    checkPiece(PieceType::Horse, Side::Red, "马", 400, 'N');
    checkPiece(PieceType::Chariot, Side::Red, "车", 900, 'R');
    checkPiece(PieceType::Cannon, Side::Red, "炮", 400, 'C');
    checkPiece(PieceType::Soldier, Side::Red, "兵", 100, 'P');

    // 黑方 7 种棋子
    checkPiece(PieceType::General, Side::Black, "将", 10000, 'k');
    checkPiece(PieceType::Advisor, Side::Black, "士", 200, 'a');
    checkPiece(PieceType::Elephant, Side::Black, "象", 200, 'b');
    checkPiece(PieceType::Horse, Side::Black, "马", 400, 'n');
    checkPiece(PieceType::Chariot, Side::Black, "车", 900, 'r');
    checkPiece(PieceType::Cannon, Side::Black, "炮", 400, 'c');
    checkPiece(PieceType::Soldier, Side::Black, "卒", 100, 'p');

    // 不认识的字符返回空指针
    check(PieceFactory::fromFenChar('x') == nullptr, "fromFenChar('x') returns nullptr");
    check(PieceFactory::fromFenChar('1') == nullptr, "fromFenChar('1') returns nullptr");
    check(PieceFactory::fromFenChar('/') == nullptr, "fromFenChar('/') returns nullptr");

    check(Piece::liveCount() == base, "liveCount is back to the starting value");

    if (failures == 0) std::cout << "all passed\n";
    return failures == 0 ? 0 : 1;
}

// 负责人：成员 A（棋子基类计数与多态的测试）
#include <iostream>
#include <memory>
#include <string>
#include <vector>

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

// 测试专用派生类：只验证基类的计数、拷贝和多态，不实现真实走法。
class TestPiece : public Piece {
public:
    explicit TestPiece(Side side) : Piece(side) {}
    TestPiece(const TestPiece& other) : Piece(other) {}

    PieceType type() const override { return PieceType::Soldier; }
    std::string name() const override { return "TestPiece"; }
    int value() const override { return 42; }
    std::vector<Position> candidateMoves(const Board&, Position) const override {
        return {};
    }
    std::unique_ptr<Piece> clone() const override {
        return std::make_unique<TestPiece>(*this);
    }
};

}  // namespace

int main() {
    const int base = Piece::liveCount();

    // 构造、拷贝构造和出作用域析构
    {
        TestPiece piece(Side::Red);
        check(piece.side() == Side::Red, "side() returns the side passed to constructor");
        check(Piece::liveCount() == base + 1, "construction increments liveCount");

        TestPiece copied(piece);
        check(copied.side() == Side::Red, "copy keeps the same side");
        check(Piece::liveCount() == base + 2, "copy construction increments liveCount");
    }
    check(Piece::liveCount() == base, "destruction restores liveCount");

    // 通过基类指针调用虚函数，以及 clone 和 reset
    {
        std::unique_ptr<Piece> piece = std::make_unique<TestPiece>(Side::Black);
        check(Piece::liveCount() == base + 1, "unique_ptr construction increments liveCount");
        check(piece->side() == Side::Black, "base pointer keeps the side");
        check(piece->type() == PieceType::Soldier, "virtual type() calls TestPiece");
        check(piece->name() == "TestPiece", "virtual name() calls TestPiece");
        check(piece->value() == 42, "virtual value() calls TestPiece");

        std::unique_ptr<Piece> cloned = piece->clone();
        check(cloned.get() != piece.get(), "clone returns a different object");
        check(cloned->side() == Side::Black, "clone keeps the same side");
        check(cloned->type() == PieceType::Soldier, "clone keeps the same piece type");
        check(Piece::liveCount() == base + 2, "clone increments liveCount");

        piece.reset();
        check(Piece::liveCount() == base + 1, "reset of base pointer decrements liveCount");
        cloned.reset();
        check(Piece::liveCount() == base, "releasing cloned object restores liveCount");
    }
    check(Piece::liveCount() == base, "liveCount is back to the starting value");

    if (failures == 0) std::cout << "all passed\n";
    return failures == 0 ? 0 : 1;
}

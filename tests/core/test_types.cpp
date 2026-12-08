// 负责人：成员 A（基础类型的测试）
#include <iostream>
#include <sstream>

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

}  // namespace

int main() {
    check(opposite(Side::Red) == Side::Black, "opposite of red is black");
    check(opposite(Side::Black) == Side::Red, "opposite of black is red");

    check(Position{0, 0}.isValid(), "(0,0) is on the board");
    check(Position{9, 8}.isValid(), "(9,8) is on the board");
    check(!Position{10, 0}.isValid(), "row 10 is off the board");
    check(!Position{0, -1}.isValid(), "col -1 is off the board");
    check(!Position{}.isValid(), "default position is invalid");

    check(Position{6, 4} + Offset{-1, 0} == Position{5, 4}, "red soldier steps forward");
    check(Position{6, 4} != Position{5, 4}, "different positions are not equal");

    check(Move{{7, 7}, {7, 4}} == Move({7, 7}, {7, 4}), "same moves are equal");
    check(Move{{7, 7}, {7, 4}} != Move({7, 4}, {7, 7}), "reversed move is different");

    std::ostringstream out;
    out << Move{{7, 7}, {7, 4}};
    check(out.str() == "h2e2", "cannon 2 to 5 prints as h2e2");

    if (failures == 0) std::cout << "all passed\n";
    return failures == 0 ? 0 : 1;
}

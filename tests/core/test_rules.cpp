// 负责人：成员 A（规则工具函数的测试）
#include <iostream>

#include "core/Rules.h"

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
    // 红方九宫：第 7~9 行、第 3~5 列
    check(rules::inPalace(Position{7, 3}, Side::Red), "red palace top-left corner");
    check(rules::inPalace(Position{7, 5}, Side::Red), "red palace top-right corner");
    check(rules::inPalace(Position{9, 3}, Side::Red), "red palace bottom-left corner");
    check(rules::inPalace(Position{9, 5}, Side::Red), "red palace bottom-right corner");
    check(rules::inPalace(Position{8, 4}, Side::Red), "red palace center");

    // 刚出红方九宫的格子
    check(!rules::inPalace(Position{6, 4}, Side::Red), "row 6 is outside red palace");
    check(!rules::inPalace(Position{8, 2}, Side::Red), "col 2 is outside red palace");
    check(!rules::inPalace(Position{8, 6}, Side::Red), "col 6 is outside red palace");

    // 红方查黑方九宫不算在九宫内
    check(!rules::inPalace(Position{1, 4}, Side::Red), "red does not own black palace center");
    check(!rules::inPalace(Position{0, 3}, Side::Red), "red does not own black palace corner");

    // 黑方九宫：第 0~2 行、第 3~5 列
    check(rules::inPalace(Position{0, 3}, Side::Black), "black palace corner");
    check(rules::inPalace(Position{2, 5}, Side::Black), "black palace opposite corner");
    check(rules::inPalace(Position{1, 4}, Side::Black), "black palace center");
    check(!rules::inPalace(Position{3, 4}, Side::Black), "row 3 is outside black palace");
    check(!rules::inPalace(Position{8, 4}, Side::Black), "black does not own red palace");

    // 棋盘外的格子
    check(!rules::inPalace(Position{-1, 4}, Side::Red), "off-board is not in red palace");
    check(!rules::inPalace(Position{-1, 4}, Side::Black), "off-board is not in black palace");

    // 过河：红方第 5、6 行未过河，第 4 行和第 0 行已过河
    check(!rules::hasCrossedRiver(Position{5, 4}, Side::Red), "red row 5 has not crossed");
    check(!rules::hasCrossedRiver(Position{6, 4}, Side::Red), "red row 6 has not crossed");
    check(rules::hasCrossedRiver(Position{4, 4}, Side::Red), "red row 4 has crossed");
    check(rules::hasCrossedRiver(Position{0, 4}, Side::Red), "red row 0 has crossed");

    // 过河：黑方第 3、4 行未过河，第 5 行已过河
    check(!rules::hasCrossedRiver(Position{3, 4}, Side::Black), "black row 3 has not crossed");
    check(!rules::hasCrossedRiver(Position{4, 4}, Side::Black), "black row 4 has not crossed");
    check(rules::hasCrossedRiver(Position{5, 4}, Side::Black), "black row 5 has crossed");

    // 棋盘外的格子
    check(!rules::hasCrossedRiver(Position{-1, 4}, Side::Red), "off-board row is not crossed");
    check(!rules::hasCrossedRiver(Position{4, 9}, Side::Black), "off-board col is not crossed");

    if (failures == 0) std::cout << "all passed\n";
    return failures == 0 ? 0 : 1;
}

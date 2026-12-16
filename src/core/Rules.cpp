// 负责人：成员 A（棋盘规则小工具：九宫和过河判断）
#include "Rules.h"

namespace rules {
    // 九宫固定是第 3~5 列，红方在第 7~9 行、黑方在第 0~2 行。
    bool inPalace (Position pos, Side side) {
        if (pos.col < 3 || pos.col > 5) return false;
        if (side == Side::Red) return pos.row >= 7 && pos.row <= 9;
        return pos.row >= 0 && pos.row <= 2;
    }

    // 河界在第 4、5 行之间：红方向前（row 减小）到 4 行及以下算过河，黑方到 5 行及以上算过河。
    bool hasCrossedRiver (Position pos,Side side) {
        if (!pos.isValid()) return false;
        if (side == Side::Red) return pos.row <= 4;
        return pos.row >= 5;
    }
}
// 负责人：成员 A（棋盘规则小工具：九宫和过河判断）
#pragma once
#include "Types.h"

// 规则相关的工具函数：不保存状态、不依赖某个类，统一放在 rules 命名空间里。
namespace rules {
    // 判断格子 pos 是否在 side 一方的九宫内：列 3~5，红方行 7~9，黑方行 0~2。
    bool inPalace (Position pos, Side side);
    // 判断格子 pos 是否已经过河：红方 row <= 4，黑方 row >= 5；越界坐标返回 false。
    bool hasCrossedRiver (Position pos,Side side);
}
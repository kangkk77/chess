#pragma once

#include <optional>
#include <string>

#include "core/Types.h"

class ChessGame;

// 人机难度：简单（随机走）、普通（优先吃最值钱的子）
enum class Difficulty { Easy, Normal };

// AI 策略抽象基类。
class AIStrategy {
public:
    virtual ~AIStrategy() = default;

    // 显示用的名字
    virtual std::string name() const = 0;
    // 为当前轮到的一方选一步棋。不做搜索，直接同步调用。
    // 对局已结束或没有合法走法时返回 std::nullopt。
    virtual std::optional<Move> chooseMove(const ChessGame& game) = 0;
};
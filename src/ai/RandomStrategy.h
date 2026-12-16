#pragma once

#include <optional>
#include <random>
#include <string>

#include "AIStrategy.h"

// 简单档 AI：从当前全部合法走法里随机选一步。
class RandomStrategy : public AIStrategy {
public:
    RandomStrategy();                           // 用随机设备生成种子，每局走法不同
    explicit RandomStrategy(unsigned int seed); // 固定种子，测试时结果可以重现

    std::string name() const override;
    std::optional<Move> chooseMove(const ChessGame& game) override;

private:
    std::mt19937 rng_;                          // 随机数引擎，每选一次状态就会变
};
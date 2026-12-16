#pragma once

#include <optional>
#include <string>

#include "AIStrategy.h"
#include "RandomStrategy.h"

// 普通档 AI：有能吃子的走法时，吃 value() 最大的那个子；没有就随机走一步。
class GreedyStrategy : public AIStrategy {
public:
    GreedyStrategy();                           // 随机部分用随机种子
    explicit GreedyStrategy(unsigned int seed); // 随机部分用固定种子，测试用

    std::string name() const override;
    std::optional<Move> chooseMove(const ChessGame& game) override;

private:
    RandomStrategy fallback_;  
};
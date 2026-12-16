#include "AIFactory.h"

#include "GreedyStrategy.h"
#include "RandomStrategy.h"

std::unique_ptr<AIStrategy> AIFactory::create(Difficulty level) {
    switch (level) {
    case Difficulty::Easy:
        return std::make_unique<RandomStrategy>();
    case Difficulty::Normal:
        return std::make_unique<GreedyStrategy>();
    }
    return nullptr;
}
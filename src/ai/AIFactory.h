#pragma once

#include <memory>

#include "AIStrategy.h"

// 按难度创建 AI 策略。调用方只拿到基类指针，不需要知道具体是哪个派生类。
class AIFactory {
public:
    static std::unique_ptr<AIStrategy> create(Difficulty level);
};
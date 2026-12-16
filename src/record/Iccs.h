#pragma once

#include <string>
#include "core/Types.h"

// ICCS 坐标和 Move 互相转换
namespace iccs {
// Move → "h2e2"
std::string toString(const Move& move);
Move parse(const std::string& text);

}
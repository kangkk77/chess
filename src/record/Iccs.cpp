#include "Iccs.h"
#include <sstream>
#include <stdexcept>

namespace iccs {

std::string toString(const Move& move) {
    std::ostringstream out;
    out << move;
    return out.str();
}

Move parse(const std::string& text) {
    if (text.size() != 4) {
        throw std::invalid_argument("走法格式错误：" + text);
    }
    // 字母减 'a' 得到列号；数字减 '0' 得到 ICCS 行号，再换算成 row = 9 - 行号
    Position from{BOARD_ROWS - 1 - (text[1] - '0'), text[0] - 'a'};
    Position to{BOARD_ROWS - 1 - (text[3] - '0'), text[2] - 'a'};
    // 写错的字符换算出来一定超出棋盘，所以只要检查是否在棋盘内
    if (!from.isValid() || !to.isValid()) {
        throw std::invalid_argument("走法格式错误：" + text);
    }
    return Move(from, to);
}

}
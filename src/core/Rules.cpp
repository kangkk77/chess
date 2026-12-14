#include "Rules.h"

namespace rules {
    bool inPalace (Position pos, Side side) {
        if (pos.col < 3 || pos.col > 5) return false;
        if (side == Side::Red) return pos.row >= 7 && pos.row <= 9;
        return pos.row >= 0 && pos.row <= 2;
    }

    bool hasCrossedRiver (Position pos,Side side) {
        if (!pos.isValid()) return false;
        if (side == Side::Red) return pos.row <= 4;
        return pos.row >= 5;
    }
}
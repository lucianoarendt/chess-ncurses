#undef NDEBUG  // garante que o assert funcione em qualquer build
#include <cassert>
#include "../board/pos.h"

int main() {
    Pos sum = Pos(3, 3) + Pos(1, 1);
    assert(sum.x == 4 && sum.y == 4);

    assert(validChessPos(Pos(0, 0)));
    assert(validChessPos(Pos(7, 7)));
    assert(!validChessPos(Pos(8, 8)));
    assert(!validChessPos(Pos(-1, 0)));
    assert(!validChessPos(Pos(0, 8)));
}
#undef NDEBUG  // keep assert enabled in every build type
#include <algorithm>
#include <cassert>
#include <vector>
#include "../board/board.h"
#include "../board/pieces/rook.h"

// A lone rook in the middle of the board slides in straight lines to the edges.
int main() {
    // Arrange: empty board and a rook at (3,3)
    Board board;
    Rook rook(Pos(3, 3), true);

    // Act: the only call under test
    std::vector<Pos> moves = rook.getPossibleMoves(&board);

    auto has = [&](Pos p) {
        return std::find(moves.begin(), moves.end(), p) != moves.end();
    };

    // Assert: the far end of each of the four directions
    assert(has(Pos(3, 7)));
    assert(has(Pos(3, 0)));
    assert(has(Pos(7, 3)));
    assert(has(Pos(0, 3)));

    // Squares that must not appear
    assert(!has(Pos(3, 3)));  // its own square
    assert(!has(Pos(4, 4)));  // diagonal

    // 7 squares on the file + 7 on the rank
    assert(moves.size() == 14);
}

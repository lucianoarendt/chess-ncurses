#undef NDEBUG  // keep assert enabled in every build type
#include <algorithm>
#include <cassert>
#include <vector>
#include "../board/board.h"
#include "../board/pieces/pawn.h"

// A white pawn on its starting square may advance one or two squares.
int main() {
    // Arrange
    Board board;
    Pawn pawn(Pos(4, 1), true);

    // Act
    std::vector<Pos> moves = pawn.getPossibleMoves(&board);

    auto has = [&](Pos p) {
        return std::find(moves.begin(), moves.end(), p) != moves.end();
    };

    // Assert
    assert(has(Pos(4, 2)));
    assert(has(Pos(4, 3)));

    // Nothing to capture on an empty board
    assert(!has(Pos(3, 2)));
    assert(!has(Pos(5, 2)));

    assert(moves.size() == 2);
}

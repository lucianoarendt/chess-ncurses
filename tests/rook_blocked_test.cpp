#undef NDEBUG  // keep assert enabled in every build type
#include <algorithm>
#include <cassert>
#include <memory>
#include <vector>
#include "../board/board.h"
#include "../board/pieces/pawn.h"
#include "../board/pieces/rook.h"

static bool has(std::vector<Pos> moves, Pos p) {
    return std::find(moves.begin(), moves.end(), p) != moves.end();
}

// A black rook stops before a friend and captures an enemy, but never jumps.
int main() {
    // Arrange
    Board board;
    Piece* rook = board.place(std::make_unique<Rook>(Pos(3, 3), false));
    board.place(std::make_unique<Pawn>(Pos(3, 5), false));
    board.place(std::make_unique<Pawn>(Pos(5, 3), true));

    // Act
    std::vector<Pos> moves = rook->getPossibleMoves(&board);

    // Assert: a friend blocks its own square
    assert(has(moves, Pos(3, 4)));
    assert(!has(moves, Pos(3, 5)));
    assert(!has(moves, Pos(3, 6)));

    // An enemy can be captured, but not jumped over
    assert(has(moves, Pos(4, 3)));
    assert(has(moves, Pos(5, 3)));
    assert(!has(moves, Pos(6, 3)));

    // up 1 + down 3 + right 2 + left 3
    assert(moves.size() == 9);
}

#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include "../board/board.h"
#include "../board/pieces/king.h"
#include "../board/pieces/knight.h"
#include "../board/pieces/rook.h"

// A capture replaces the enemy piece and leaves the starting square empty.
int main() {
    // Arrange: neither king is in check
    Board board;
    King white_king(Pos(4, 0), true);
    King black_king(Pos(4, 7), false);
    Rook rook(Pos(0, 0), true);
    Knight enemy(Pos(0, 5), false);
    board.place(&white_king);
    board.place(&black_king);
    board.place(&rook);
    board.place(&enemy);

    // Act
    bool moved = board.move(Pos(0, 0), Pos(0, 5));

    // Assert
    assert(moved);
    assert(board.getPiece(Pos(0, 5)) == &rook);
    assert(board.getPiece(Pos(0, 0)) == nullptr);
    assert(rook.getPos() == Pos(0, 5));
    assert(board.getTurnColor() == false);  // now it is black's turn
}

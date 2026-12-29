#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <memory>
#include "../board/board.h"
#include "../board/pieces/king.h"
#include "../board/pieces/knight.h"
#include "../board/pieces/rook.h"

// A capture replaces the enemy piece and leaves the starting square empty.
int main() {
    // Arrange: neither king is in check
    Board board;
    board.place(std::make_unique<King>(Pos(4, 0), true));
    board.place(std::make_unique<King>(Pos(4, 7), false));
    Piece* rook = board.place(std::make_unique<Rook>(Pos(0, 0), true));
    board.place(std::make_unique<Knight>(Pos(0, 5), false));

    // Act
    bool moved = board.move(Pos(0, 0), Pos(0, 5));

    // Assert
    assert(moved);
    assert(board.getPiece(Pos(0, 5)) == rook);
    assert(board.getPiece(Pos(0, 0)) == nullptr);
    assert(rook->getPos() == Pos(0, 5));
    assert(board.getTurnColor() == false);  // now it is black's turn
}

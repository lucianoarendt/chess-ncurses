#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <memory>
#include "../board/board.h"
#include "../board/pieces/king.h"
#include "../board/pieces/pawn.h"
#include "../board/pieces/queen.h"
#include "../board/pieces/rook.h"

// The king is trapped behind its own pawns.
static void check_without_escape_is_checkmate() {
    Board board;
    board.place(std::make_unique<King>(Pos(7, 0), true));
    board.place(std::make_unique<Rook>(Pos(0, 0), true));
    board.place(std::make_unique<King>(Pos(7, 7), false));
    board.place(std::make_unique<Pawn>(Pos(5, 6), false));
    board.place(std::make_unique<Pawn>(Pos(6, 6), false));
    board.place(std::make_unique<Pawn>(Pos(7, 6), false));

    assert(!board.isCheckmate());
    assert(board.move(Pos(0, 0), Pos(0, 7)));
    assert(board.isCheckmate());
    assert(!board.isStalemate());
}

// Same position, but another piece can step in front of the king.
static void check_that_can_be_blocked_is_not_checkmate() {
    Board board;
    board.place(std::make_unique<King>(Pos(7, 0), true));
    board.place(std::make_unique<Rook>(Pos(0, 0), true));
    board.place(std::make_unique<King>(Pos(7, 7), false));
    board.place(std::make_unique<Pawn>(Pos(5, 6), false));
    board.place(std::make_unique<Pawn>(Pos(6, 6), false));
    board.place(std::make_unique<Pawn>(Pos(7, 6), false));
    board.place(std::make_unique<Rook>(Pos(1, 3), false));

    assert(board.move(Pos(0, 0), Pos(0, 7)));
    assert(board.hasCheck(false));
    assert(!board.isCheckmate());
    assert(board.move(Pos(1, 3), Pos(1, 7)));  // the block is legal
}

static void stalemate_is_not_checkmate() {
    Board board;
    board.place(std::make_unique<King>(Pos(7, 0), true));
    board.place(std::make_unique<Queen>(Pos(1, 0), true));
    board.place(std::make_unique<King>(Pos(0, 7), false));

    assert(board.move(Pos(1, 0), Pos(1, 5)));
    assert(board.isStalemate());
    assert(!board.isCheckmate());
}

int main() {
    check_without_escape_is_checkmate();
    check_that_can_be_blocked_is_not_checkmate();
    stalemate_is_not_checkmate();
}

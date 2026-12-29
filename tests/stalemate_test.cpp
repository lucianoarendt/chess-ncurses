#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include "../board/board.h"
#include "../board/pieces/king.h"
#include "../board/pieces/queen.h"

// Black is not in check, but every black move would put the king in check.
static void no_legal_moves_without_check_is_stalemate() {
    Board board;
    King white_king(Pos(7, 0), true);
    Queen queen(Pos(1, 0), true);
    King black_king(Pos(0, 7), false);
    board.place(&white_king);
    board.place(&queen);
    board.place(&black_king);

    assert(!board.isStalemate());
    assert(board.move(Pos(1, 0), Pos(1, 5)));

    assert(!board.hasCheck(false));
    assert(board.isStalemate());

    // Asking a question must not change the board
    assert(board.getPiece(Pos(0, 7)) == &black_king);
    assert(black_king.getPos() == Pos(0, 7));
    assert(board.getPiece(Pos(0, 6)) == nullptr);
}

static void checkmate_is_not_stalemate() {
    Board board;
    King white_king(Pos(2, 5), true);
    Queen queen(Pos(1, 0), true);
    King black_king(Pos(0, 7), false);
    board.place(&white_king);
    board.place(&queen);
    board.place(&black_king);

    assert(board.move(Pos(1, 0), Pos(1, 6)));

    assert(board.hasCheck(false));
    assert(!board.isStalemate());
}

int main() {
    no_legal_moves_without_check_is_stalemate();
    checkmate_is_not_stalemate();
}

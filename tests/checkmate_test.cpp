#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include "../board/board.h"
#include "../board/pieces/king.h"
#include "../board/pieces/pawn.h"
#include "../board/pieces/queen.h"
#include "../board/pieces/rook.h"

// The king is trapped behind its own pawns.
static void check_without_escape_is_checkmate() {
    Board board;
    King white_king(Pos(7, 0), true);
    Rook white_rook(Pos(0, 0), true);
    King black_king(Pos(7, 7), false);
    Pawn pawn_f(Pos(5, 6), false);
    Pawn pawn_g(Pos(6, 6), false);
    Pawn pawn_h(Pos(7, 6), false);
    board.place(&white_king);
    board.place(&white_rook);
    board.place(&black_king);
    board.place(&pawn_f);
    board.place(&pawn_g);
    board.place(&pawn_h);

    assert(!board.isCheckmate());
    assert(board.move(Pos(0, 0), Pos(0, 7)));
    assert(board.isCheckmate());
    assert(!board.isStalemate());
}

// Same position, but another piece can step in front of the king.
static void check_that_can_be_blocked_is_not_checkmate() {
    Board board;
    King white_king(Pos(7, 0), true);
    Rook white_rook(Pos(0, 0), true);
    King black_king(Pos(7, 7), false);
    Pawn pawn_f(Pos(5, 6), false);
    Pawn pawn_g(Pos(6, 6), false);
    Pawn pawn_h(Pos(7, 6), false);
    Rook black_rook(Pos(1, 3), false);
    board.place(&white_king);
    board.place(&white_rook);
    board.place(&black_king);
    board.place(&pawn_f);
    board.place(&pawn_g);
    board.place(&pawn_h);
    board.place(&black_rook);

    assert(board.move(Pos(0, 0), Pos(0, 7)));
    assert(board.hasCheck(false));
    assert(!board.isCheckmate());
    assert(board.move(Pos(1, 3), Pos(1, 7)));  // the block is legal
}

static void stalemate_is_not_checkmate() {
    Board board;
    King white_king(Pos(7, 0), true);
    Queen queen(Pos(1, 0), true);
    King black_king(Pos(0, 7), false);
    board.place(&white_king);
    board.place(&queen);
    board.place(&black_king);

    assert(board.move(Pos(1, 0), Pos(1, 5)));
    assert(board.isStalemate());
    assert(!board.isCheckmate());
}

int main() {
    check_without_escape_is_checkmate();
    check_that_can_be_blocked_is_not_checkmate();
    stalemate_is_not_checkmate();
}

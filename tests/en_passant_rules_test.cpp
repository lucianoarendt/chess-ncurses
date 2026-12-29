#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include "../board/board.h"
#include "../board/pieces/king.h"
#include "../board/pieces/knight.h"
#include "../board/pieces/pawn.h"
#include "../board/pieces/rook.h"

static void en_passant_expires_after_one_move() {
    Board board;
    King white_king(Pos(0, 0), true);
    King black_king(Pos(0, 7), false);
    Pawn white_pawn(Pos(4, 4), true);
    Pawn black_pawn(Pos(3, 6), false);
    board.place(&white_king);
    board.place(&black_king);
    board.place(&white_pawn);
    board.place(&black_pawn);

    assert(board.move(Pos(0, 0), Pos(1, 0)));  // any white move
    assert(board.move(Pos(3, 6), Pos(3, 4)));  // en passant is available now
    assert(board.move(Pos(1, 0), Pos(0, 0)));  // white does something else
    assert(board.move(Pos(0, 7), Pos(1, 7)));  // any black move

    assert(!board.move(Pos(4, 4), Pos(3, 5)));
    assert(board.getPiece(Pos(3, 4)) == &black_pawn);
}

// Both pawns leave the rank at once, opening it for the rook.
static void en_passant_cannot_expose_the_king() {
    Board board;
    King white_king(Pos(0, 3), true);
    King black_king(Pos(0, 7), false);
    Pawn white_pawn(Pos(4, 4), true);
    Pawn black_pawn(Pos(3, 6), false);
    Rook black_rook(Pos(7, 4), false);
    board.place(&white_king);
    board.place(&black_king);
    board.place(&white_pawn);
    board.place(&black_pawn);
    board.place(&black_rook);

    assert(board.move(Pos(0, 3), Pos(0, 4)));
    assert(board.move(Pos(3, 6), Pos(3, 4)));
    assert(!board.move(Pos(4, 4), Pos(3, 5)));

    // A rejected move must leave everything as it was
    assert(board.getPiece(Pos(4, 4)) == &white_pawn);
    assert(board.getPiece(Pos(3, 4)) == &black_pawn);
    assert(board.getPiece(Pos(3, 5)) == nullptr);
    assert(white_pawn.getPos() == Pos(4, 4));
    assert(board.getTurnColor() == true);
}

// Only pawns capture en passant: for a knight this is an ordinary square.
static void knight_on_the_skipped_square_captures_nothing() {
    Board board;
    King white_king(Pos(0, 0), true);
    King black_king(Pos(0, 7), false);
    Knight knight(Pos(5, 4), true);
    Pawn black_pawn(Pos(3, 6), false);
    board.place(&white_king);
    board.place(&black_king);
    board.place(&knight);
    board.place(&black_pawn);

    assert(board.move(Pos(0, 0), Pos(1, 0)));  // any white move
    assert(board.move(Pos(3, 6), Pos(3, 4)));  // black skips (3,5)
    assert(board.move(Pos(5, 4), Pos(3, 5)));

    assert(board.getPiece(Pos(3, 5)) == &knight);
    assert(board.getPiece(Pos(3, 4)) == &black_pawn);
}

// A diagonal capture also covers two squares, but it is not a double step.
static void diagonal_capture_does_not_allow_en_passant() {
    Board board;
    King white_king(Pos(0, 0), true);
    King black_king(Pos(0, 7), false);
    Pawn white_pawn(Pos(4, 4), true);
    Knight black_knight(Pos(3, 5), false);
    Pawn black_pawn(Pos(2, 5), false);
    board.place(&white_king);
    board.place(&black_king);
    board.place(&white_pawn);
    board.place(&black_knight);
    board.place(&black_pawn);

    assert(board.move(Pos(4, 4), Pos(3, 5)));
    assert(!board.move(Pos(2, 5), Pos(3, 4)));
    assert(board.getPiece(Pos(3, 5)) == &white_pawn);
}

int main() {
    en_passant_expires_after_one_move();
    en_passant_cannot_expose_the_king();
    knight_on_the_skipped_square_captures_nothing();
    diagonal_capture_does_not_allow_en_passant();
}

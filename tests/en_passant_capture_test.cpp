#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <memory>
#include "../board/board.h"
#include "../board/pieces/king.h"
#include "../board/pieces/pawn.h"

// The captured pawn is not on the square where the capturing pawn lands.
static void white_captures_en_passant() {
    Board board;
    board.place(std::make_unique<King>(Pos(0, 0), true));
    board.place(std::make_unique<King>(Pos(0, 7), false));
    Piece* white_pawn = board.place(std::make_unique<Pawn>(Pos(4, 4), true));
    board.place(std::make_unique<Pawn>(Pos(3, 6), false));

    assert(board.move(Pos(0, 0), Pos(1, 0)));  // any white move
    assert(board.move(Pos(3, 6), Pos(3, 4)));  // black skips (3,5)
    assert(board.move(Pos(4, 4), Pos(3, 5)));  // en passant

    assert(board.getPiece(Pos(3, 5)) == white_pawn);
    assert(board.getPiece(Pos(4, 4)) == nullptr);
    assert(board.getPiece(Pos(3, 4)) == nullptr);  // the captured pawn is gone
}

static void black_captures_en_passant() {
    Board board;
    board.place(std::make_unique<King>(Pos(0, 0), true));
    board.place(std::make_unique<King>(Pos(0, 7), false));
    board.place(std::make_unique<Pawn>(Pos(3, 1), true));
    Piece* black_pawn = board.place(std::make_unique<Pawn>(Pos(2, 3), false));

    assert(board.move(Pos(3, 1), Pos(3, 3)));  // white skips (3,2)
    assert(board.move(Pos(2, 3), Pos(3, 2)));  // en passant

    assert(board.getPiece(Pos(3, 2)) == black_pawn);
    assert(board.getPiece(Pos(2, 3)) == nullptr);
    assert(board.getPiece(Pos(3, 3)) == nullptr);  // the captured pawn is gone
}

int main() {
    white_captures_en_passant();
    black_captures_en_passant();
}

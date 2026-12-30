#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <memory>
#include "../board/board.h"
#include "../board/pieces/bishop.h"
#include "../board/pieces/king.h"
#include "../board/pieces/knight.h"
#include "../board/pieces/rook.h"

static void both_sides_can_castle() {
    Board board;
    Piece* white_king = board.place(std::make_unique<King>(Pos(4, 0), true));
    Piece* white_rook = board.place(std::make_unique<Rook>(Pos(7, 0), true));
    Piece* black_king = board.place(std::make_unique<King>(Pos(4, 7), false));
    Piece* black_rook = board.place(std::make_unique<Rook>(Pos(0, 7), false));

    // White castles kingside: the king moves two squares, the rook jumps over it
    assert(board.move(Pos(4, 0), Pos(6, 0)));
    assert(board.getPiece(Pos(6, 0)) == white_king);
    assert(board.getPiece(Pos(5, 0)) == white_rook);
    assert(white_rook->getPos() == Pos(5, 0));
    assert(board.getPiece(Pos(4, 0)) == nullptr);
    assert(board.getPiece(Pos(7, 0)) == nullptr);
    assert(board.getTurnColor() == false);  // two pieces moved, but it is one move

    // Black castles queenside
    assert(board.move(Pos(4, 7), Pos(2, 7)));
    assert(board.getPiece(Pos(2, 7)) == black_king);
    assert(board.getPiece(Pos(3, 7)) == black_rook);
    assert(black_rook->getPos() == Pos(3, 7));
    assert(board.getPiece(Pos(4, 7)) == nullptr);
    assert(board.getPiece(Pos(0, 7)) == nullptr);
    assert(board.getTurnColor() == true);
}

static void every_square_between_king_and_rook_must_be_empty() {
    Board board;
    Piece* king = board.place(std::make_unique<King>(Pos(4, 0), true));
    board.place(std::make_unique<King>(Pos(4, 7), false));
    board.place(std::make_unique<Rook>(Pos(0, 0), true));
    board.place(std::make_unique<Rook>(Pos(7, 0), true));
    board.place(std::make_unique<Knight>(Pos(1, 0), true));  // only the rook would cross it
    board.place(std::make_unique<Bishop>(Pos(5, 0), true));

    assert(!board.move(Pos(4, 0), Pos(2, 0)));
    assert(!board.move(Pos(4, 0), Pos(6, 0)));

    // A rejected move must leave everything as it was
    assert(board.getPiece(Pos(4, 0)) == king);
    assert(king->getPos() == Pos(4, 0));
    assert(board.getTurnColor() == true);
}

static void castling_needs_a_rook_in_the_corner() {
    Board board;
    Piece* king = board.place(std::make_unique<King>(Pos(4, 0), true));
    board.place(std::make_unique<King>(Pos(4, 7), false));
    board.place(std::make_unique<Bishop>(Pos(7, 0), true));  // and the other corner is empty

    assert(!board.move(Pos(4, 0), Pos(6, 0)));
    assert(!board.move(Pos(4, 0), Pos(2, 0)));
    assert(board.getPiece(Pos(4, 0)) == king);
}

int main() {
    both_sides_can_castle();
    every_square_between_king_and_rook_must_be_empty();
    castling_needs_a_rook_in_the_corner();
}

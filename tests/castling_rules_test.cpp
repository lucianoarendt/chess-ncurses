#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <memory>
#include "../board/board.h"
#include "../board/pieces/bishop.h"
#include "../board/pieces/king.h"
#include "../board/pieces/pawn.h"
#include "../board/pieces/rook.h"

static const Pos KING(4, 0), KINGSIDE(6, 0), QUEENSIDE(2, 0);

// White is ready to castle on both sides; each scenario adds what it needs
static void place_castling_pieces(Board& board, Pos black_king) {
    board.place(std::make_unique<King>(KING, true));
    board.place(std::make_unique<Rook>(Pos(0, 0), true));
    board.place(std::make_unique<Rook>(Pos(7, 0), true));
    board.place(std::make_unique<King>(black_king, false));
}

static void cannot_castle_out_of_check() {
    Board board;
    place_castling_pieces(board, Pos(0, 7));
    board.place(std::make_unique<Rook>(Pos(4, 7), false));  // attacks the king

    assert(!board.move(KING, KINGSIDE));
    assert(!board.move(KING, QUEENSIDE));
}

static void cannot_castle_through_an_attacked_square() {
    Board board;
    place_castling_pieces(board, Pos(0, 7));
    board.place(std::make_unique<Rook>(Pos(5, 7), false));  // attacks (5, 0)

    assert(!board.move(KING, KINGSIDE));
    assert(board.move(KING, QUEENSIDE));  // the other side is safe
}

static void cannot_castle_into_check() {
    Board board;
    place_castling_pieces(board, Pos(0, 7));
    board.place(std::make_unique<Rook>(Pos(6, 7), false));  // attacks (6, 0)
    Piece* king = board.getPiece(KING);
    Piece* rook = board.getPiece(Pos(7, 0));

    assert(!board.move(KING, KINGSIDE));

    // A rejected move must leave everything as it was
    assert(board.getPiece(KING) == king);
    assert(king->getPos() == KING);
    assert(board.getPiece(Pos(7, 0)) == rook);
    assert(rook->getPos() == Pos(7, 0));
    assert(board.getTurnColor() == true);
}

static void only_the_king_needs_safe_squares() {
    Board board;
    place_castling_pieces(board, Pos(7, 7));
    board.place(std::make_unique<Rook>(Pos(1, 7), false));  // attacks (1, 0), crossed by the rook

    assert(board.move(KING, QUEENSIDE));
}

static void king_that_moved_cannot_castle() {
    Board board;
    place_castling_pieces(board, Pos(4, 7));

    assert(board.move(KING, Pos(4, 1)));
    assert(board.move(Pos(4, 7), Pos(4, 6)));
    assert(board.move(Pos(4, 1), KING));  // back home, but it is too late
    assert(board.move(Pos(4, 6), Pos(4, 7)));

    assert(!board.move(KING, KINGSIDE));
    assert(!board.move(KING, QUEENSIDE));
}

static void rook_that_moved_only_loses_its_own_side() {
    Board board;
    place_castling_pieces(board, Pos(4, 7));

    assert(board.move(Pos(7, 0), Pos(7, 1)));
    assert(board.move(Pos(4, 7), Pos(4, 6)));
    assert(board.move(Pos(7, 1), Pos(7, 0)));
    assert(board.move(Pos(4, 6), Pos(4, 7)));

    assert(!board.move(KING, KINGSIDE));
    assert(board.move(KING, QUEENSIDE));
}

static void captured_rook_cannot_be_replaced() {
    Board board;
    place_castling_pieces(board, Pos(4, 7));
    board.place(std::make_unique<Rook>(Pos(6, 0), true));
    board.place(std::make_unique<Pawn>(Pos(0, 1), true));
    board.place(std::make_unique<Bishop>(Pos(3, 4), false));

    assert(board.move(Pos(0, 1), Pos(0, 2)));
    assert(board.move(Pos(3, 4), Pos(7, 0)));  // the bishop takes the corner rook
    assert(board.move(Pos(6, 0), Pos(7, 0)));  // another rook takes its place
    assert(board.move(Pos(4, 7), Pos(4, 6)));

    assert(!board.move(KING, KINGSIDE));
}

static void a_rook_from_another_rank_does_not_matter() {
    Board board;
    place_castling_pieces(board, Pos(4, 7));
    board.place(std::make_unique<Rook>(Pos(7, 4), true));

    assert(board.move(Pos(7, 4), Pos(6, 4)));  // same file as the corner rook
    assert(board.move(Pos(4, 7), Pos(4, 6)));

    assert(board.move(KING, KINGSIDE));
}

static void one_square_step_is_not_castling() {
    Board board;
    Piece* king = board.place(std::make_unique<King>(Pos(5, 0), true));
    Piece* rook = board.place(std::make_unique<Rook>(Pos(7, 0), true));
    board.place(std::make_unique<King>(Pos(4, 7), false));

    assert(board.move(Pos(5, 0), Pos(6, 0)));
    assert(board.getPiece(Pos(6, 0)) == king);
    assert(board.getPiece(Pos(7, 0)) == rook);  // the rook stays
}

static void cannot_castle_out_of_turn() {
    Board board;
    board.place(std::make_unique<King>(KING, true));
    Piece* king = board.place(std::make_unique<King>(Pos(4, 7), false));
    board.place(std::make_unique<Rook>(Pos(7, 7), false));

    assert(!board.move(Pos(4, 7), Pos(6, 7)));  // white moves first
    assert(board.getPiece(Pos(4, 7)) == king);
    assert(board.getTurnColor() == true);
}

int main() {
    one_square_step_is_not_castling();
    cannot_castle_out_of_turn();
    cannot_castle_into_check();
    king_that_moved_cannot_castle();
    rook_that_moved_only_loses_its_own_side();
    captured_rook_cannot_be_replaced();
    a_rook_from_another_rank_does_not_matter();
    only_the_king_needs_safe_squares();
    cannot_castle_out_of_check();
    cannot_castle_through_an_attacked_square();
}

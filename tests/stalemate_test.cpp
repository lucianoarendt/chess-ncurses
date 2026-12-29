#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <memory>
#include "../board/board.h"
#include "../board/pieces/king.h"
#include "../board/pieces/queen.h"

// Black is not in check, but every black move would put the king in check.
static void no_legal_moves_without_check_is_stalemate() {
    Board board;
    board.place(std::make_unique<King>(Pos(7, 0), true));
    board.place(std::make_unique<Queen>(Pos(1, 0), true));
    Piece* black_king = board.place(std::make_unique<King>(Pos(0, 7), false));

    assert(!board.isStalemate());
    assert(board.move(Pos(1, 0), Pos(1, 5)));

    assert(!board.hasCheck(false));
    assert(board.isStalemate());

    // Asking a question must not change the board
    assert(board.getPiece(Pos(0, 7)) == black_king);
    assert(black_king->getPos() == Pos(0, 7));
    assert(board.getPiece(Pos(0, 6)) == nullptr);
}

static void checkmate_is_not_stalemate() {
    Board board;
    board.place(std::make_unique<King>(Pos(2, 5), true));
    board.place(std::make_unique<Queen>(Pos(1, 0), true));
    board.place(std::make_unique<King>(Pos(0, 7), false));

    assert(board.move(Pos(1, 0), Pos(1, 6)));

    assert(board.hasCheck(false));
    assert(!board.isStalemate());
}

int main() {
    no_legal_moves_without_check_is_stalemate();
    checkmate_is_not_stalemate();
}

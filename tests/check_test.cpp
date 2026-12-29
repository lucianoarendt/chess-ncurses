#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <memory>
#include "../board/board.h"
#include "../board/pieces/king.h"
#include "../board/pieces/rook.h"

// A pinned piece may slide along the pin, but never expose its king.
static void pinned_rook_cannot_expose_its_king() {
    Board board;
    board.place(std::make_unique<King>(Pos(4, 0), true));
    board.place(std::make_unique<King>(Pos(0, 7), false));
    Piece* pinned = board.place(std::make_unique<Rook>(Pos(4, 3), true));
    board.place(std::make_unique<Rook>(Pos(4, 7), false));

    assert(!board.move(Pos(4, 3), Pos(1, 3)));

    // A rejected move must leave everything as it was
    assert(board.getPiece(Pos(4, 3)) == pinned);
    assert(board.getPiece(Pos(1, 3)) == nullptr);
    assert(pinned->getPos() == Pos(4, 3));
    assert(board.getTurnColor() == true);

    assert(board.move(Pos(4, 3), Pos(4, 5)));
}

static void king_cannot_step_into_an_attacked_square() {
    Board board;
    board.place(std::make_unique<King>(Pos(4, 0), true));
    board.place(std::make_unique<King>(Pos(0, 7), false));
    board.place(std::make_unique<Rook>(Pos(3, 7), false));

    assert(!board.move(Pos(4, 0), Pos(3, 0)));
    assert(board.move(Pos(4, 0), Pos(5, 0)));
}

static void king_can_capture_an_undefended_attacker() {
    Board board;
    board.place(std::make_unique<King>(Pos(4, 0), true));
    board.place(std::make_unique<King>(Pos(0, 7), false));
    board.place(std::make_unique<Rook>(Pos(4, 1), false));

    assert(board.hasCheck(true));
    assert(board.move(Pos(4, 0), Pos(4, 1)));
    assert(!board.hasCheck(true));
}

int main() {
    pinned_rook_cannot_expose_its_king();
    king_cannot_step_into_an_attacked_square();
    king_can_capture_an_undefended_attacker();
}

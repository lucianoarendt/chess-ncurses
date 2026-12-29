#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <memory>
#include "../board/board.h"
#include "../board/pieces/king.h"
#include "../board/pieces/pawn.h"

static void pawn_becomes_a_queen_by_default() {
    Board board;
    board.place(std::make_unique<King>(Pos(4, 0), true));
    board.place(std::make_unique<King>(Pos(7, 7), false));
    board.place(std::make_unique<Pawn>(Pos(0, 6), true));

    assert(board.move(Pos(0, 6), Pos(0, 7)));

    Piece* promoted = board.getPiece(Pos(0, 7));
    assert(promoted != nullptr);
    assert(promoted->getName() == 'Q');
    assert(promoted->getColor() == true);
    assert(promoted->getPos() == Pos(0, 7));
    assert(board.getPiece(Pos(0, 6)) == nullptr);

    // The new piece is really in play: it attacks along the last rank
    assert(board.hasCheck(false));
}

static void player_may_choose_another_piece() {
    Board board;
    board.place(std::make_unique<King>(Pos(4, 0), true));
    board.place(std::make_unique<King>(Pos(7, 7), false));
    board.place(std::make_unique<Pawn>(Pos(0, 1), false));

    assert(board.move(Pos(4, 0), Pos(4, 1)));  // any white move
    assert(board.move(Pos(0, 1), Pos(0, 0), 'N'));

    Piece* promoted = board.getPiece(Pos(0, 0));
    assert(promoted != nullptr);
    assert(promoted->getName() == 'N');
    assert(promoted->getColor() == false);
}

static void pawn_cannot_become_a_king_or_stay_a_pawn() {
    Board board;
    board.place(std::make_unique<King>(Pos(4, 0), true));
    board.place(std::make_unique<King>(Pos(7, 7), false));
    Piece* pawn = board.place(std::make_unique<Pawn>(Pos(0, 6), true));

    assert(!board.move(Pos(0, 6), Pos(0, 7), 'K'));
    assert(!board.move(Pos(0, 6), Pos(0, 7), 'P'));

    // A rejected move must leave everything as it was
    assert(board.getPiece(Pos(0, 6)) == pawn);
    assert(board.getPiece(Pos(0, 7)) == nullptr);
    assert(board.getTurnColor() == true);
}

int main() {
    pawn_becomes_a_queen_by_default();
    player_may_choose_another_piece();
    pawn_cannot_become_a_king_or_stay_a_pawn();
}

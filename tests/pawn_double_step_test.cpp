#undef NDEBUG  // keep assert enabled in every build type
#include <algorithm>
#include <cassert>
#include <vector>
#include "../board/board.h"
#include "../board/pieces/king.h"
#include "../board/pieces/pawn.h"

static bool has(std::vector<Pos> moves, Pos p) {
    return std::find(moves.begin(), moves.end(), p) != moves.end();
}

static void double_step_is_not_available_after_the_pawn_moved() {
    Board board;
    King white_king(Pos(0, 0), true);
    King black_king(Pos(0, 7), false);
    Pawn pawn(Pos(4, 1), true);
    board.place(&white_king);
    board.place(&black_king);
    board.place(&pawn);

    assert(board.move(Pos(4, 1), Pos(4, 3)));
    assert(board.move(Pos(0, 7), Pos(1, 7)));

    std::vector<Pos> moves = pawn.getPossibleMoves(&board);
    assert(has(moves, Pos(4, 4)));
    assert(moves.size() == 1);
}

// The rule depends on the square, not on who put the pawn there.
static void double_step_needs_the_starting_rank() {
    Board board;
    Pawn white(Pos(2, 2), true);
    Pawn black(Pos(5, 5), false);
    board.place(&white);
    board.place(&black);

    assert(white.getPossibleMoves(&board).size() == 1);
    assert(black.getPossibleMoves(&board).size() == 1);
}

static void both_colors_may_double_step_from_their_starting_rank() {
    Board board;
    Pawn white(Pos(2, 1), true);
    Pawn black(Pos(5, 6), false);
    board.place(&white);
    board.place(&black);

    assert(has(white.getPossibleMoves(&board), Pos(2, 3)));
    assert(has(black.getPossibleMoves(&board), Pos(5, 4)));
}

int main() {
    both_colors_may_double_step_from_their_starting_rank();
    double_step_is_not_available_after_the_pawn_moved();
    double_step_needs_the_starting_rank();
}

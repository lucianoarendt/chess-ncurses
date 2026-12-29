#undef NDEBUG  // keep assert enabled in every build type
#include <algorithm>
#include <cassert>
#include <vector>
#include "../board/board.h"
#include "../board/pieces/pawn.h"
#include "../board/pieces/rook.h"

static bool has(std::vector<Pos> moves, Pos p) {
    return std::find(moves.begin(), moves.end(), p) != moves.end();
}

static void enemy_two_squares_ahead_blocks_only_the_double_step() {
    Board board;
    Pawn pawn(Pos(4, 1), true);
    Rook enemy(Pos(4, 3), false);
    board.place(&pawn);
    board.place(&enemy);

    std::vector<Pos> moves = pawn.getPossibleMoves(&board);

    assert(has(moves, Pos(4, 2)));
    assert(moves.size() == 1);
}

// A pawn can neither capture straight ahead nor jump over a piece.
static void enemy_right_ahead_blocks_both_steps() {
    Board board;
    Pawn pawn(Pos(4, 1), true);
    Rook enemy(Pos(4, 2), false);
    board.place(&pawn);
    board.place(&enemy);

    assert(pawn.getPossibleMoves(&board).empty());
}

int main() {
    enemy_two_squares_ahead_blocks_only_the_double_step();
    enemy_right_ahead_blocks_both_steps();
}

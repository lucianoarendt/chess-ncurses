#undef NDEBUG  // keep assert enabled in every build type
#include <algorithm>
#include <cassert>
#include <memory>
#include <vector>
#include "../board/board.h"
#include "../board/pieces/pawn.h"
#include "../board/pieces/rook.h"

static bool has(std::vector<Pos> moves, Pos p) {
    return std::find(moves.begin(), moves.end(), p) != moves.end();
}

static void enemy_two_squares_ahead_blocks_only_the_double_step() {
    Board board;
    Piece* pawn = board.place(std::make_unique<Pawn>(Pos(4, 1), true));
    board.place(std::make_unique<Rook>(Pos(4, 3), false));

    std::vector<Pos> moves = pawn->getPossibleMoves(&board);

    assert(has(moves, Pos(4, 2)));
    assert(moves.size() == 1);
}

// A pawn can neither capture straight ahead nor jump over a piece.
static void enemy_right_ahead_blocks_both_steps() {
    Board board;
    Piece* pawn = board.place(std::make_unique<Pawn>(Pos(4, 1), true));
    board.place(std::make_unique<Rook>(Pos(4, 2), false));

    assert(pawn->getPossibleMoves(&board).empty());
}

int main() {
    enemy_two_squares_ahead_blocks_only_the_double_step();
    enemy_right_ahead_blocks_both_steps();
}

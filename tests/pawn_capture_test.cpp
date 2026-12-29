#undef NDEBUG  // keep assert enabled in every build type
#include <algorithm>
#include <cassert>
#include <vector>
#include "../board/board.h"
#include "../board/pieces/knight.h"
#include "../board/pieces/pawn.h"
#include "../board/pieces/rook.h"

static bool has(std::vector<Pos> moves, Pos p) {
    return std::find(moves.begin(), moves.end(), p) != moves.end();
}

// A pawn moves straight but captures diagonally: these are separate rules.
static void blocked_pawn_can_still_capture() {
    Board board;
    Pawn pawn(Pos(4, 3), true);
    Rook blocker(Pos(4, 4), false);
    Knight enemy(Pos(3, 4), false);
    Knight friendly(Pos(5, 4), true);
    board.place(&pawn);
    board.place(&blocker);
    board.place(&enemy);
    board.place(&friendly);

    std::vector<Pos> moves = pawn.getPossibleMoves(&board);

    assert(has(moves, Pos(3, 4)));
    assert(!has(moves, Pos(5, 4)));
    assert(moves.size() == 1);
}

static void pawn_with_a_blocked_double_step_can_still_capture() {
    Board board;
    Pawn pawn(Pos(4, 1), true);
    Rook blocker(Pos(4, 3), false);
    Knight enemy(Pos(5, 2), false);
    board.place(&pawn);
    board.place(&blocker);
    board.place(&enemy);

    std::vector<Pos> moves = pawn.getPossibleMoves(&board);

    assert(has(moves, Pos(4, 2)));
    assert(has(moves, Pos(5, 2)));
    assert(moves.size() == 2);
}

int main() {
    blocked_pawn_can_still_capture();
    pawn_with_a_blocked_double_step_can_still_capture();
}

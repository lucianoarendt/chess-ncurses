#undef NDEBUG  // keep assert enabled in every build type
#include <algorithm>
#include <cassert>
#include <vector>
#include "../board/board.h"
#include "../board/pieces/pawn.h"

static bool has(std::vector<Pos> moves, Pos p) {
    return std::find(moves.begin(), moves.end(), p) != moves.end();
}

// A pawn must never look at, or move to, a square outside the board.
int main() {
    Board board;

    // Last rank: nowhere left to go
    Pawn last_rank(Pos(4, 7), true);
    assert(last_rank.getPossibleMoves(&board).empty());

    // First file: there is no square to the left
    Pawn first_file(Pos(0, 1), true);
    std::vector<Pos> moves = first_file.getPossibleMoves(&board);
    assert(has(moves, Pos(0, 2)));
    assert(has(moves, Pos(0, 3)));
    assert(moves.size() == 2);

    // Last file: there is no square to the right
    Pawn last_file(Pos(7, 1), true);
    moves = last_file.getPossibleMoves(&board);
    assert(has(moves, Pos(7, 2)));
    assert(has(moves, Pos(7, 3)));
    assert(moves.size() == 2);
}

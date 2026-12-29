#undef NDEBUG  // keep assert enabled in every build type
#include <algorithm>
#include <cassert>
#include <memory>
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
    Piece* pawn = board.place(std::make_unique<Pawn>(Pos(4, 3), true));
    board.place(std::make_unique<Rook>(Pos(4, 4), false));
    board.place(std::make_unique<Knight>(Pos(3, 4), false));
    board.place(std::make_unique<Knight>(Pos(5, 4), true));

    std::vector<Pos> moves = pawn->getPossibleMoves(&board);

    assert(has(moves, Pos(3, 4)));
    assert(!has(moves, Pos(5, 4)));
    assert(moves.size() == 1);
}

static void pawn_with_a_blocked_double_step_can_still_capture() {
    Board board;
    Piece* pawn = board.place(std::make_unique<Pawn>(Pos(4, 1), true));
    board.place(std::make_unique<Rook>(Pos(4, 3), false));
    board.place(std::make_unique<Knight>(Pos(5, 2), false));

    std::vector<Pos> moves = pawn->getPossibleMoves(&board);

    assert(has(moves, Pos(4, 2)));
    assert(has(moves, Pos(5, 2)));
    assert(moves.size() == 2);
}

int main() {
    blocked_pawn_can_still_capture();
    pawn_with_a_blocked_double_step_can_still_capture();
}

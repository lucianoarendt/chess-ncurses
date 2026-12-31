#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include "../board/board.h"
#include "../board/fen.h"

static void white_to_move() {
    // The pieces contain the letter b, but the turn is w
    Board board = boardFromFen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");

    assert(board.getTurnColor() == true);
    assert(!board.move(Pos(4, 6), Pos(4, 4)));  // not black's turn
    assert(board.move(Pos(4, 1), Pos(4, 3)));
}

static void black_to_move() {
    Board board = boardFromFen("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq - 0 1");

    assert(board.getTurnColor() == false);
    assert(!board.move(Pos(4, 1), Pos(4, 3)));  // not white's turn
    assert(board.move(Pos(4, 6), Pos(4, 4)));
    assert(board.getTurnColor() == true);  // the turns alternate from there
}

static void same_pieces_different_result() {
    // The black king has no safe square, but that only matters on black's turn
    Board black_turn = boardFromFen("k7/2Q5/1K6/8/8/8/8/8 b - - 0 1");
    assert(black_turn.isStalemate());

    Board white_turn = boardFromFen("k7/2Q5/1K6/8/8/8/8/8 w - - 0 1");
    assert(!white_turn.isStalemate());
}

static void black_can_start_checkmated() {
    Board board = boardFromFen("R5k1/5ppp/8/8/8/8/8/4K3 b - - 0 1");

    assert(board.isCheckmate());
}

int main() {
    white_to_move();
    black_to_move();
    same_pieces_different_result();
    black_can_start_checkmated();
}

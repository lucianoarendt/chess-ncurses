#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include "../board/board.h"
#include "../board/fen.h"

static void white_can_capture_at_once() {
    // Black has just played d7-d5, jumping over d6
    Board board = boardFromFen("4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1");

    assert(board.isEnPassantTarget(Pos(3, 5)));
    assert(board.move(Pos(4, 4), Pos(3, 5)));
    assert(board.getPiece(Pos(3, 4)) == nullptr);  // the captured pawn is gone
}

static void black_can_capture_at_once() {
    // White has just played d2-d4, jumping over d3
    Board board = boardFromFen("4k3/8/8/8/3Pp3/8/8/4K3 b - d3 0 1");

    assert(board.isEnPassantTarget(Pos(3, 2)));
    assert(board.move(Pos(4, 3), Pos(3, 2)));
    assert(board.getPiece(Pos(3, 3)) == nullptr);
}

static void dash_means_no_en_passant() {
    // Same pieces as the first scenario, but the last move was another one
    Board board = boardFromFen("4k3/8/8/3pP3/8/8/8/4K3 w - - 0 1");

    assert(!board.move(Pos(4, 4), Pos(3, 5)));
}

static void first_and_last_files_are_read() {
    Board a_file = boardFromFen("4k3/8/8/pP6/8/8/8/4K3 w - a6 0 1");
    assert(a_file.isEnPassantTarget(Pos(0, 5)));

    Board h_file = boardFromFen("4k3/8/8/8/6pP/8/8/4K3 b - h3 0 1");
    assert(h_file.isEnPassantTarget(Pos(7, 2)));
}

static void target_from_fen_still_expires() {
    Board board = boardFromFen("4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1");

    assert(board.move(Pos(4, 0), Pos(4, 1)));
    assert(board.move(Pos(4, 7), Pos(4, 6)));
    assert(!board.move(Pos(4, 4), Pos(3, 5)));
}

int main() {
    white_can_capture_at_once();
    black_can_capture_at_once();
    dash_means_no_en_passant();
    first_and_last_files_are_read();
    target_from_fen_still_expires();
}

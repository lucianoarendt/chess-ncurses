#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <stdexcept>
#include <string>
#include "../board/board.h"
#include "../board/fen.h"

static bool is_rejected(const std::string& fen) {
    try {
        boardFromFen(fen);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

static void each_side_has_exactly_one_king() {
    assert(is_rejected("8/8/8/8/8/8/8/8 w - - 0 1"));       // empty board
    assert(is_rejected("4k3/8/8/8/8/8/8/8 w - - 0 1"));     // no white king
    assert(is_rejected("8/8/8/8/8/8/8/4K3 w - - 0 1"));     // no black king
    assert(is_rejected("4k3/8/8/8/8/8/8/K3K3 w - - 0 1"));  // two white kings
    assert(is_rejected("k3k3/8/8/8/8/8/8/4K3 w - - 0 1"));  // two black kings
}

static void pawns_are_never_on_the_first_or_last_rank() {
    assert(is_rejected("P3k3/8/8/8/8/8/8/4K3 w - - 0 1"));  // should have been promoted
    assert(is_rejected("4k3/8/8/8/8/8/8/p3K3 w - - 0 1"));
    assert(is_rejected("4k3/8/8/8/8/8/8/P3K3 w - - 0 1"));  // behind its starting rank
    assert(is_rejected("p3k3/8/8/8/8/8/8/4K3 w - - 0 1"));
}

static void whoever_just_moved_is_not_in_check() {
    assert(is_rejected("4k3/8/8/8/8/8/8/K3R3 w - - 0 1"));  // white could capture the king
    assert(is_rejected("4r2k/8/8/8/8/8/8/4K3 b - - 0 1"));  // black could capture the king
    assert(is_rejected("8/8/8/3kK3/8/8/8/8 w - - 0 1"));    // kings side by side
}

static void possible_positions_are_still_accepted() {
    assert(!is_rejected("4k3/8/8/8/8/8/8/K3R3 b - - 0 1"));  // in check, and it is black's turn
    assert(!is_rejected("4r2k/8/8/8/8/8/8/4K3 w - - 0 1"));  // in check, and it is white's turn
    assert(!is_rejected("4k3/P7/8/8/8/8/p7/4K3 w - - 0 1"));  // pawns about to be promoted
    assert(!is_rejected("QQQQk3/8/8/8/8/8/8/4K3 b - - 0 1"));  // many queens are fine
}

int main() {
    each_side_has_exactly_one_king();
    pawns_are_never_on_the_first_or_last_rank();
    whoever_just_moved_is_not_in_check();
    possible_positions_are_still_accepted();
}

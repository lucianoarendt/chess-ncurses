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

static void needs_an_enemy_pawn_in_front() {
    assert(is_rejected("4k3/8/8/4P3/8/8/8/4K3 w - d6 0 1"));    // nothing on d5
    assert(is_rejected("4k3/8/8/3qP3/8/8/8/4K3 w - d6 0 1"));   // a queen on d5
    assert(is_rejected("4k3/8/8/3PP3/8/8/8/4K3 w - d6 0 1"));   // a white pawn on d5
    assert(is_rejected("4k3/8/8/8/4p3/8/8/4K3 b - d3 0 1"));    // nothing on d4
}

static void the_pawn_must_have_had_a_free_path() {
    assert(is_rejected("4k3/8/3n4/3pP3/8/8/8/4K3 w - d6 0 1"));  // d6 is occupied
    assert(is_rejected("4k3/3n4/8/3pP3/8/8/8/4K3 w - d6 0 1"));  // d7 is occupied
    assert(is_rejected("4k3/8/8/8/3Pp3/3N4/8/4K3 b - d3 0 1"));  // d3 is occupied
    assert(is_rejected("4k3/8/8/8/3Pp3/8/3N4/4K3 b - d3 0 1"));  // d2 is occupied
}

static void the_rank_depends_on_the_turn() {
    assert(is_rejected("4k3/8/8/8/3Pp3/8/8/4K3 w - d3 0 1"));  // white cannot capture its own pawn
    assert(is_rejected("4k3/8/8/3pP3/8/8/8/4K3 b - d6 0 1"));
    assert(is_rejected("4k3/8/3p4/8/8/8/8/4K3 w - d7 0 1"));   // that pawn moved only one square
}

static void the_text_must_be_a_square() {
    const std::string start = "4k3/8/8/3pP3/8/8/8/4K3 w - ";

    for (const std::string text : {"d", "6", "6d", "d9", "i6", "D6", "dd6", "d66"})
        assert(is_rejected(start + text + " 0 1"));
}

static void valid_targets_are_still_accepted() {
    assert(!is_rejected("4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1"));
    assert(!is_rejected("4k3/8/8/8/3Pp3/8/8/4K3 b - d3 0 1"));
    assert(!is_rejected("4k3/8/8/3p4/8/8/8/4K3 w - d6 0 1"));  // valid even if nobody can capture
    assert(!is_rejected("4k3/8/8/3pP3/8/8/8/4K3 w - - 0 1"));
}

int main() {
    needs_an_enemy_pawn_in_front();
    the_pawn_must_have_had_a_free_path();
    the_rank_depends_on_the_turn();
    the_text_must_be_a_square();
    valid_targets_are_still_accepted();
}

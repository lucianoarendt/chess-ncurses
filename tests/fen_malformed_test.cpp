#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <stdexcept>
#include <string>
#include "../board/fen.h"

static bool is_rejected(const std::string& fen) {
    try {
        boardFromFen(fen);
    } catch (const std::invalid_argument&) {
        return true;
    }
    return false;
}

static void every_rank_has_eight_squares() {
    const std::string rest = " w - - 0 1";

    assert(is_rejected("4k2/8/8/8/8/8/8/4K3" + rest));   // first rank is short
    assert(is_rejected("4k3/8/8/7/8/8/8/4K3" + rest));   // a middle rank is short
    assert(is_rejected("4k3/8/8/8/8/8/8/4K2" + rest));   // last rank is short
    assert(is_rejected("4k3/8/8//8/8/8/4K3" + rest));    // a rank is empty

    assert(is_rejected("4k4/8/8/8/8/8/8/4K3" + rest));   // too long, ends with a number
    assert(is_rejected("4k3/8/8/8/8/8/8/4K3R" + rest));  // too long, ends with a piece
}

static void there_are_exactly_eight_ranks() {
    const std::string rest = " w - - 0 1";

    assert(is_rejected("4k3/8/8/8/8/8/4K3" + rest));      // seven
    assert(is_rejected("4k3/8/8/8/8/8/8/4K3/8" + rest));  // nine
    assert(is_rejected("4k3/8/8/8/8/8/8/4K3/" + rest));   // a slash at the end
}

static void turn_is_only_w_or_b() {
    const std::string pieces = "4k3/8/8/8/8/8/8/4K3";

    assert(is_rejected(pieces + " x - - 0 1"));
    assert(is_rejected(pieces + " W - - 0 1"));
    assert(is_rejected(pieces + " white - - 0 1"));
}

static void incomplete_text_is_rejected() {
    assert(is_rejected(""));
    assert(is_rejected("   "));
    assert(is_rejected("4k3/8/8/8/8/8/8/4K3"));
    assert(is_rejected("4k3/8/8/8/8/8/8/4K3 w"));
    assert(is_rejected("4k3/8/8/8/8/8/8/4K3 w -"));
}

static void unknown_letters_are_rejected() {
    assert(is_rejected("4k3/8/8/3x4/8/8/8/4K3 w - - 0 1"));
    assert(is_rejected("4k3/8/8/8/8/8/8/4K3 w X - 0 1"));
}

static void well_formed_text_is_still_accepted() {
    assert(!is_rejected("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));
    assert(!is_rejected("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R b KQkq - 0 1"));
    assert(!is_rejected("7k/8/8/8/8/8/8/K7 b - - 0 1"));
}

int main() {
    every_rank_has_eight_squares();
    there_are_exactly_eight_ranks();
    turn_is_only_w_or_b();
    incomplete_text_is_rejected();
    unknown_letters_are_rejected();
    well_formed_text_is_still_accepted();
}

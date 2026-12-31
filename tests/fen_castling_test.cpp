#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <string>
#include "../board/board.h"
#include "../board/fen.h"

static const std::string PIECES = "r3k2r/8/8/8/8/8/8/R3K2R";

// Uses the FEN letters: K and Q for white, k and q for black
static bool can_castle(const std::string& rights, char letter) {
    const bool white = letter == 'K' || letter == 'Q';
    const bool king_side = letter == 'K' || letter == 'k';
    const int rank = white ? 0 : 7;

    Board board = boardFromFen(PIECES + (white ? " w " : " b ") + rights + " - 0 1");
    return board.move(Pos(4, rank), Pos(king_side ? 6 : 2, rank));
}

static void dash_means_nobody_can_castle() {
    assert(!can_castle("-", 'K'));
    assert(!can_castle("-", 'Q'));
    assert(!can_castle("-", 'k'));
    assert(!can_castle("-", 'q'));
}

static void all_letters_mean_everybody_can_castle() {
    assert(can_castle("KQkq", 'K'));
    assert(can_castle("KQkq", 'Q'));
    assert(can_castle("KQkq", 'k'));
    assert(can_castle("KQkq", 'q'));
}

static void each_letter_gives_only_its_own_right() {
    const std::string letters = "KQkq";

    for (char given : letters)
        for (char tried : letters)
            assert(can_castle(std::string(1, given), tried) == (given == tried));
}

static void letters_can_be_combined() {
    assert(can_castle("Kq", 'K'));
    assert(!can_castle("Kq", 'Q'));
    assert(!can_castle("Kq", 'k'));
    assert(can_castle("Kq", 'q'));
}

static void rights_from_fen_are_still_lost_by_moving() {
    Board board = boardFromFen(PIECES + " w KQkq - 0 1");

    assert(board.move(Pos(7, 0), Pos(7, 1)));
    assert(board.move(Pos(4, 7), Pos(4, 6)));
    assert(board.move(Pos(7, 1), Pos(7, 0)));
    assert(board.move(Pos(4, 6), Pos(4, 7)));

    assert(!board.move(Pos(4, 0), Pos(6, 0)));
    assert(board.move(Pos(4, 0), Pos(2, 0)));
}

int main() {
    dash_means_nobody_can_castle();
    all_letters_mean_everybody_can_castle();
    each_letter_gives_only_its_own_right();
    letters_can_be_combined();
    rights_from_fen_are_still_lost_by_moving();
}

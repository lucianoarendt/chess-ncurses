#undef NDEBUG  // keep assert enabled in every build type
#include <cassert>
#include <string>
#include "../board/board.h"
#include "../board/fen.h"
#include "../board/pieces/piece.h"

static const std::string START = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

static bool has_piece(Board& board, Pos pos, char name, bool color) {
    Piece* piece = board.getPiece(pos);
    return piece != nullptr && piece->getName() == name && piece->getColor() == color;
}

static void starting_position_has_every_piece() {
    Board board = boardFromFen(START);
    const std::string back_rank = "RNBQKBNR";

    for (int x = 0; x < 8; x++) {
        assert(has_piece(board, Pos(x, 0), back_rank[x], true));
        assert(has_piece(board, Pos(x, 1), 'P', true));
        assert(has_piece(board, Pos(x, 6), 'P', false));
        assert(has_piece(board, Pos(x, 7), back_rank[x], false));

        for (int y = 2; y < 6; y++)
            assert(board.getPiece(Pos(x, y)) == nullptr);
    }
}

static void digits_skip_empty_squares() {
    // Nothing is symmetric here, so a flipped or mirrored board cannot pass
    Board board = boardFromFen("8/1n6/8/8/3k2P1/8/2R5/K7 w - - 0 1");

    assert(has_piece(board, Pos(1, 6), 'N', false));
    assert(has_piece(board, Pos(3, 3), 'K', false));
    assert(has_piece(board, Pos(6, 3), 'P', true));
    assert(has_piece(board, Pos(2, 1), 'R', true));
    assert(has_piece(board, Pos(0, 0), 'K', true));

    int pieces = 0;
    for (int x = 0; x < 8; x++)
        for (int y = 0; y < 8; y++)
            if (board.getPiece(Pos(x, y)) != nullptr) pieces++;
    assert(pieces == 5);
}

static void a_whole_game_can_be_played() {
    Board board = boardFromFen(START);

    // Fool's mate, the shortest possible game
    assert(board.move(Pos(5, 1), Pos(5, 2)));
    assert(board.move(Pos(4, 6), Pos(4, 4)));
    assert(board.move(Pos(6, 1), Pos(6, 3)));
    assert(board.move(Pos(3, 7), Pos(7, 3)));

    assert(board.isCheckmate());
}

int main() {
    starting_position_has_every_piece();
    digits_skip_empty_squares();
    a_whole_game_can_be_played();
}

#undef NDEBUG  // keep assert enabled in every build type
#include <algorithm>
#include <cassert>
#include <vector>
#include "../board/board.h"
#include "../board/pieces/knight.h"

// A knight in the corner: six of its eight jumps leave the board.
int main() {
    // Arrange
    Board board;
    Knight knight(Pos(0, 0), true);

    // Act
    std::vector<Pos> moves = knight.getPossibleMoves(&board);

    auto has = [&](Pos p) {
        return std::find(moves.begin(), moves.end(), p) != moves.end();
    };

    // Assert
    assert(has(Pos(1, 2)));
    assert(has(Pos(2, 1)));
    assert(moves.size() == 2);
}

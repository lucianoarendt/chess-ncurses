#ifndef _MOVE_
#define _MOVE_
#include <memory>
#include "pieces/piece.h"

struct Move {
    Piece* moved; //only observes: the board still owns it
    Pos from;
    Pos to;
    std::unique_ptr<Piece> captured; //owns it while it is off the board
    Pos capturedAt;
};

#endif
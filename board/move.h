#ifndef _MOVE_
#define _MOVE_
#include "pieces/piece.h"

struct Move {
    Piece* moved;
    Pos from;
    Pos to;
    Piece* captured;
    Pos capturedAt;
};

#endif
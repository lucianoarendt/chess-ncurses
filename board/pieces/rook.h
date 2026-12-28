#ifndef _NCC_ROOK_
#define _NCC_ROOK_
#include "piece.h"
#include <vector>

class Rook : public Piece{
    public:
        Rook(Pos p, bool color);
        std::vector<Pos> getPossibleMoves(Board* board) override;
};

#endif
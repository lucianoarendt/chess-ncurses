#ifndef _NCC_BISHOP_
#define _NCC_BISHOP_
#include "piece.h"
#include <vector>

class Bishop : public Piece{
    public:
        Bishop(Pos p, bool color);
        std::vector<Pos> getPossibleMoves(Board* board) override;
};

#endif
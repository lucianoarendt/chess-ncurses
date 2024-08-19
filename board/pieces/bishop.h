#ifndef _NCC_BISHOP_
#define _NCC_BISHOP_
#include "piece.h"
#include <vector>

class Bishop : public Piece{
    public:
        Bishop(Vect p, bool color);
        std::vector<Vect> getPossibleMoves(Board* board) override;
};

#endif
#ifndef _NCC_KNIGHT_
#define _NCC_KNIGHT_
#include "piece.h"
#include <vector>

class Knight : public Piece{
    public:
        Knight(Vect p, bool color);
        std::vector<Vect> getPossibleMoves(Board* board) override;
};

#endif
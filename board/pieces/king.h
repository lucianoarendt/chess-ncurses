#ifndef _NCC_KING_
#define _NCC_KING_
#include "piece.h"
#include <vector>

class King : public Piece{
    public:
        King(Vect p, bool color);
        std::vector<Vect> getPossibleMoves(Board* board) override;
};

#endif
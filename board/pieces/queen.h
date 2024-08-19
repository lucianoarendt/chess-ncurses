#ifndef _NCC_QUEEN_
#define _NCC_QUEEN_
#include "piece.h"
#include <vector>

class Queen : public Piece{
    public:
        Queen(Vect p, bool color);
        std::vector<Vect> getPossibleMoves() override;
};

#endif
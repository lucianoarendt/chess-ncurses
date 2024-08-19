#ifndef _NCC_ROOK_
#define _NCC_ROOK_
#include "piece.h"
#include <vector>

class Rook : public Piece{
    public:
        Rook(Vect p, bool color);
        std::vector<Vect> getPossibleMoves(Board* board) override;
};

#endif
#ifndef _NCC_KING_
#define _NCC_KING_
#include "piece.h"
#include <vector>

class King : public Piece{
    public:
        King(Pos p, bool color);
        std::vector<Pos> getPossibleMoves(Board* board) override;
};

#endif
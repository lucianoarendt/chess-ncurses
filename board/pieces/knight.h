#ifndef _NCC_KNIGHT_
#define _NCC_KNIGHT_
#include "piece.h"
#include <vector>

class Knight : public Piece{
    public:
        Knight(Pos p, bool color);
        std::vector<Pos> getPossibleMoves(Board* board) override;
};

#endif
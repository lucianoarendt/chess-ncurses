#ifndef _NCC_QUEEN_
#define _NCC_QUEEN_
#include "piece.h"
#include <vector>

class Queen : public Piece{
    public:
        Queen(Pos p, bool color);
        std::vector<Pos> getPossibleMoves(Board* board) override;
};

#endif
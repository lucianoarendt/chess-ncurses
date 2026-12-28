#ifndef _NCC_PAWN_
#define _NCC_PAWN_
#include "piece.h"
#include <vector>

class Pawn : public Piece{
    private:
        bool firstMove = true;
    public:
        Pawn(Pos p, bool color);
        std::vector<Pos> getPossibleMoves(Board* board) override;
};

#endif
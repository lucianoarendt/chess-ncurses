#ifndef _NCC_BOARD_
#define _NCC_BOARD_
#include "pieces/piece.h"

class Board{
private:
    Piece* board[8][8];
    bool turnColor = 1;
public:
    Board();
    Piece* getPiece(Vect pos);
    bool move(Vect ipos, Vect fpos);
    bool getTurnColor();
};

#endif
#ifndef _NCC_BOARD_
#define _NCC_BOARD_
#include "pieces/piece.h"

class Board{
private:
    Piece* board[8][8];

    Piece* pieces[2][16];

    bool turnColor = 1;
public:
    Board();
    Piece* getPiece(Vect pos);
    bool isStalemate();
    bool move(Vect ipos, Vect fpos);
    bool hasCheck(bool color);
    bool getTurnColor();
};

#endif
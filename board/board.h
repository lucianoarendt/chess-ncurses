#ifndef _NCC_BOARD_
#define _NCC_BOARD_
#include "pos.h"

class Piece;

class Board{
private:
    Piece* board[8][8];

    bool turnColor = 1;
    Piece* findKing(bool color);
    Piece* moveBrute(Piece* p, Pos pos);
    void undoMoveBrute(Piece* captured, Pos ipos, Pos fpos);
public:
    Board();
    Piece* getPiece(Pos pos);
    void place(Piece* pos);
    bool isStalemate();
    bool move(Pos ipos, Pos fpos);
    bool hasCheck(bool color);
    bool getTurnColor();
};

#endif
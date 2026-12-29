#ifndef _NCC_BOARD_
#define _NCC_BOARD_
#include "pos.h"
#include "move.h"
#include <optional>

class Piece;

class Board{
private:
    Piece* board[8][8];

    bool turnColor = 1;
    Piece* findKing(bool color);
    Move moveBrute(Pos from, Pos to);
    void undoMoveBrute(Move m);

    std::optional<Pos> enPassantTarget;
    bool isEnPassantCapture(Piece* p, Pos to);
    bool hasLegalMoves();
public:
    Board();
    Piece* getPiece(Pos pos);
    void place(Piece* pos);
    bool move(Pos ipos, Pos fpos);
    bool hasCheck(bool color);
    bool isStalemate();
    bool isCheckmate();
    bool getTurnColor();

    bool isEnPassantTarget(const Pos& pos) const;
};

#endif
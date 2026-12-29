#ifndef _NC_PIECE_
#define _NC_PIECE_
#include <vector>
#include "../pos.h"


class Board;

class Piece{
protected:
    Pos pos;
    std::vector<Pos> *movDirs;
    char name;
    char code;
    bool color;
    bool restrained;

    Piece(Pos p, bool color, char name, std::vector<Pos> movDirs, bool restrained=false);

    std::vector<Pos> getDefaultPossibleMoves(Board* board);
public:
    virtual ~Piece() = default;
    virtual std::vector<Pos> getPossibleMoves(Board* board) = 0;
    char getName();
    bool getColor();
    Pos getPos();
    void setPos(Pos pos);
};

#endif
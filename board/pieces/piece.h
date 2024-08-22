#ifndef _NC_PIECE_
#define _NC_PIECE_
#include <vector>
#include "../board.h"

bool validChessPos(Vect pos);

class Vect{
public:
    int x, y;
    Vect(int x=0, int y=0);

    Vect operator+(Vect const& obj);
    Vect operator-(Vect const& obj);
    Vect operator*(int obj);
    bool operator==(Vect const& obj);
    bool operator!=(Vect const& obj);
};

class Piece{
protected:
    Vect pos;
    std::vector<Vect> *movDirs;
    char name;
    bool color;
    bool restrained;

    Piece(Vect p, bool color, char name, std::vector<Vect> movDirs, bool restrained=false);

    std::vector<Vect> getDefaultPossibleMoves(Board* board);
public:
    virtual std::vector<Vect> getPossibleMoves(Board* board);
    char getName();
    bool getColor();
    Vect getPos();
    void setPos(Vect pos);
    void kill();
    bool isAlive();
};

#endif
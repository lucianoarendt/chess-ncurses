#ifndef _NC_PIECE_
#define _NC_PIECE_
#include <vector>

bool validChessPos(Vect pos);

class Vect{
public:
    int x, y;
    Vect(int x=0, int y=0);

    Vect operator+(Vect const& obj);
    Vect operator-(Vect const& obj);
    Vect operator*(int obj);
};

class Piece{
protected:
    Vect pos;
    std::vector<Vect> *movDirs;
    char name;
    bool color;
    bool restrained;

    Piece(Vect p, bool color, char name, std::vector<Vect> movDirs, bool restrained=false);

    std::vector<Vect> getDefaultPossibleMoves();
public:
    virtual std::vector<Vect> getPossibleMoves();
    char getName();
};

#endif
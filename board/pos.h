#ifndef _NC_PoS_
#define _NC_PoS_

class Pos{
public:
    int x, y;
    Pos(int x=0, int y=0);

    Pos operator+(Pos const& obj) const;
    Pos operator-(Pos const& obj) const;
    Pos operator*(int obj) const;
    bool operator==(Pos const& obj) const;
    bool operator!=(Pos const& obj) const;
};

bool validChessPos(Pos pos);    

#endif
#include "pos.h"

Pos::Pos(int x, int y){
    this->x = x;
    this->y = y;
}

Pos Pos::operator+(Pos const& obj) const{
    Pos ret = *this;
    ret.x += obj.x;
    ret.y += obj.y;

    return ret;
};

Pos Pos::operator-(Pos const& obj) const{
    Pos ret = *this;;
    ret.x -= obj.x;
    ret.y -= obj.y;

    return ret;
};

Pos Pos::operator*(int obj) const{
    Pos ret = *this;;
    ret.x *= obj;
    ret.y *= obj;

    return ret;
}

bool Pos::operator==(Pos const& obj) const {
    return this->x == obj.x && this->y == obj.y;
}
bool Pos::operator!=(Pos const& obj) const{
    return !(this->x == obj.x && this->y == obj.y);
}

bool validChessPos(Pos pos){
    return !(
        pos.x < 0 || pos.x >= 8 || pos.y < 0 || pos.y >= 8
    );
}

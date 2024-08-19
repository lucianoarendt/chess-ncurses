#include "pawn.h"

Pawn::Pawn(Vect p, bool color)
:Piece(p, color, 'P', std::vector<Vect>(0), true){
    
}

std::vector<Vect> Pawn::getPossibleMoves(Board* board){
    std::vector<Vect> possibleMoves(2);
    Vect dir = this->color?Vect(0,1):Vect(0,-1);

    possibleMoves.push_back(this->pos+dir);
    if(this->firstMove){
        possibleMoves.push_back(this->pos+dir*2);
    }
}
#include "pawn.h"

Pawn::Pawn(Vect p, bool color)
:Piece(p, color, 'P', std::vector<Vect>((size_t)0), true){
    
}

std::vector<Vect> Pawn::getPossibleMoves(){
    std::vector<Vect> possibleMoves((size_t)2);
    Vect dir = this->color?Vect(0,1):Vect(0,-1);

    possibleMoves.push_back(this->pos+dir);
    if(this->firstMove){
        possibleMoves.push_back(this->pos+dir*2);
    }
}
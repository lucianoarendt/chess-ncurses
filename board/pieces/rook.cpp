#include "rook.h"

Rook::Rook(Vect p, bool color)
:Piece(p, color, 'R', std::vector<Vect>({
    Vect(0,1), Vect(0,-1), Vect(1,0), Vect(-1,0)
}), false){
    
}

std::vector<Vect> Rook::getPossibleMoves(){
    std::vector<Vect> possibleMoves = this->getDefaultPossibleMoves();
    return possibleMoves;
}
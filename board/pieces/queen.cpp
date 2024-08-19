#include "queen.h"

Queen::Queen(Vect p, bool color)
:Piece(p, color, 'K', std::vector<Vect>({
    Vect(0,1), Vect(0,-1), Vect(1,0), Vect(-1,0),
    Vect(1,1), Vect(-1,-1), Vect(-1,1), Vect(1,-1)
}), false){
    
}

std::vector<Vect> Queen::getPossibleMoves(Board* board){
    std::vector<Vect> possibleMoves = this->getDefaultPossibleMoves(board);
    return possibleMoves;
}
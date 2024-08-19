#include "knight.h"

Knight::Knight(Vect p, bool color)
:Piece(p, color, 'C', std::vector<Vect>({
    Vect(2,1), Vect(2,-1), Vect(1,2), Vect(-1,2), Vect(1,-2), Vect(-1,-2), Vect(-2,1), Vect(-2,-1),
}), true){
    
}

std::vector<Vect> Knight::getPossibleMoves(Board* board){
    std::vector<Vect> possibleMoves = this->getDefaultPossibleMoves(board);
    return possibleMoves;
}
#include "bishop.h"

Bishop::Bishop(Vect p, bool color)
:Piece(p, color, 'K', std::vector<Vect>({
    Vect(1,1), Vect(-1,-1), Vect(-1,1), Vect(1,-1)
}), false){
    
}

std::vector<Vect> Bishop::getPossibleMoves(Board* board){
    std::vector<Vect> possibleMoves = this->getDefaultPossibleMoves(board);
    return possibleMoves;
}
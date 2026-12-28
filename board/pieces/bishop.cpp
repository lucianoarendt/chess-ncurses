#include "bishop.h"

Bishop::Bishop(Pos p, bool color)
:Piece(p, color, 'B', std::vector<Pos>({
    Pos(1,1), Pos(-1,-1), Pos(-1,1), Pos(1,-1)
}), false){
    
}

std::vector<Pos> Bishop::getPossibleMoves(Board* board){
    std::vector<Pos> possibleMoves = this->getDefaultPossibleMoves(board);
    return possibleMoves;
}
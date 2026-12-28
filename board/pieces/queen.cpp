#include "queen.h"

Queen::Queen(Pos p, bool color)
:Piece(p, color, 'Q', std::vector<Pos>({
    Pos(0,1), Pos(0,-1), Pos(1,0), Pos(-1,0),
    Pos(1,1), Pos(-1,-1), Pos(-1,1), Pos(1,-1)
}), false){
    
}

std::vector<Pos> Queen::getPossibleMoves(Board* board){
    std::vector<Pos> possibleMoves = this->getDefaultPossibleMoves(board);
    return possibleMoves;
}
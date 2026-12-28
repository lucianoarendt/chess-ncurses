#include "king.h"

King::King(Pos p, bool color)
:Piece(p, color, 'K', std::vector<Pos>({
    Pos(0,1), Pos(0,-1), Pos(1,0), Pos(-1,0),
    Pos(1,1), Pos(-1,-1), Pos(-1,1), Pos(1,-1)
}), true){
    
}

std::vector<Pos> King::getPossibleMoves(Board* board){
    std::vector<Pos> possibleMoves = this->getDefaultPossibleMoves(board);
    return possibleMoves;
}
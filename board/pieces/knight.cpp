#include "knight.h"

Knight::Knight(Pos p, bool color)
:Piece(p, color, 'N', std::vector<Pos>({
    Pos(2,1), Pos(2,-1), Pos(1,2), Pos(-1,2), Pos(1,-2), Pos(-1,-2), Pos(-2,1), Pos(-2,-1),
}), true){
    
}

std::vector<Pos> Knight::getPossibleMoves(Board* board){
    std::vector<Pos> possibleMoves = this->getDefaultPossibleMoves(board);
    return possibleMoves;
}
#include "rook.h"

Rook::Rook(Pos p, bool color)
:Piece(p, color, 'R', std::vector<Pos>({
    Pos(0,1), Pos(0,-1), Pos(1,0), Pos(-1,0)
}), false){
    
}

std::vector<Pos> Rook::getPossibleMoves(Board* board){
    std::vector<Pos> possibleMoves = this->getDefaultPossibleMoves(board);
    return possibleMoves;
}
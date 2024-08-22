#include "pawn.h"

Pawn::Pawn(Vect p, bool color)
:Piece(p, color, 'P', std::vector<Vect>(0), true){
    
}

std::vector<Vect> Pawn::getPossibleMoves(Board* board){
    std::vector<Vect> possibleMoves(2);
    Vect dir = this->color?Vect(0,1):Vect(0,-1);

    Vect currMove = this->pos+dir;
    if(board->getPiece(currMove) == NULL)
        possibleMoves.push_back(currMove);
    
    currMove = this->pos+dir*2;
    if(this->firstMove && board->getPiece(currMove) == NULL){
        possibleMoves.push_back(currMove);
    }

    Vect left(-1,0), right(1,0);
    Piece* toCapturePiece = board->getPiece(left+dir);
    if(toCapturePiece!=NULL && toCapturePiece->getColor() != this->getColor()){
        possibleMoves.push_back(left+dir);
    }

    toCapturePiece = board->getPiece(right+dir);
    if(toCapturePiece!=NULL && toCapturePiece->getColor() != this->getColor()){
        possibleMoves.push_back(right+dir);
    }

    return possibleMoves;
}
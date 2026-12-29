#include "pawn.h"
#include "../board.h"

Pawn::Pawn(Pos p, bool color)
:Piece(p, color, 'P', std::vector<Pos>(0), true){
    
}

std::vector<Pos> Pawn::getPossibleMoves(Board* board){
    std::vector<Pos> possibleMoves;
    Pos dir = this->color?Pos(0,1):Pos(0,-1);

    auto addPossibleMove = [&](Pos p) {
        if(validChessPos(p)) possibleMoves.push_back(p);
    };

    Pos currMove = this->pos+dir;
    if(board->getPiece(currMove) != nullptr)
        return possibleMoves;
    
    addPossibleMove(currMove);
    
    currMove = this->pos+dir*2;
    if(this->firstMove && board->getPiece(currMove) != nullptr)
        return possibleMoves;
        
    addPossibleMove(currMove);
    

    Pos left(-1,0), right(1,0);
    Piece* toCapturePiece = board->getPiece(left+dir+pos);
    if(toCapturePiece!=nullptr && toCapturePiece->getColor() != this->getColor()){
        addPossibleMove(left+dir+pos);
    }

    toCapturePiece = board->getPiece(right+dir+pos);
    if(toCapturePiece!=nullptr && toCapturePiece->getColor() != this->getColor()){
        addPossibleMove(right+dir+pos);
    }

    return possibleMoves;
}
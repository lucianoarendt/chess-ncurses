#include "pawn.h"
#include "../board.h"

Pawn::Pawn(Pos p, bool color)
:Piece(p, color, 'P', std::vector<Pos>(0), true){
    
}

bool Pawn::isOnStartingRank(){
    return this->color?(this->pos.y == 1):(this->pos.y == 6);
}

std::vector<Pos> Pawn::getPossibleMoves(Board* board){
    std::vector<Pos> possibleMoves;
    Pos dir = this->color?Pos(0,1):Pos(0,-1);

    auto addPossibleMove = [&](Pos p) {
        if(validChessPos(p)) possibleMoves.push_back(p);
    };

    Pos left(-1,0), right(1,0);
    Piece* toCapturePiece = board->getPiece(left+dir+pos);
    bool hasCapturablePiece = toCapturePiece!=nullptr && toCapturePiece->getColor() != this->getColor();

    if(hasCapturablePiece || board->isEnPassantTarget(left+dir+pos)){
        addPossibleMove(left+dir+pos);
    }

    toCapturePiece = board->getPiece(right+dir+pos);
    hasCapturablePiece = toCapturePiece!=nullptr && toCapturePiece->getColor() != this->getColor();

    if(hasCapturablePiece || board->isEnPassantTarget(right+dir+pos)){
        addPossibleMove(right+dir+pos);
    }

    Pos currMove = this->pos+dir;
    if(board->getPiece(currMove) != nullptr)
        return possibleMoves;
    
    addPossibleMove(currMove);
    
    currMove = this->pos+dir*2;
    if(this->isOnStartingRank() && board->getPiece(currMove) == nullptr)
        addPossibleMove(currMove);

    return possibleMoves;
}
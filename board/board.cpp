#include "board.h"
#include "vector"
#include <algorithm>

#define FOUND(vec, item) (std::find(vec.begin(), vec.end(), item) != vec.end())

Board::Board(){
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++)
            this->board[i][j] = NULL;
}

Piece* Board::getPiece(Vect pos){
    return this->board[pos.x][pos.y];
}

bool Board::getTurnColor(){
    return this->turnColor;
}

//Returns if there's a check in the king of the given color
bool Board::hasCheck(bool color){
    Vect king = this->pieces[color][0]->getPos();

    for(Piece* p: this->pieces[!color]){
        std::vector<Vect> possibleMoves = p->getPossibleMoves(this);

        if(FOUND(possibleMoves, king)){
            return true;
        }
    }

    return false;
}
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

//if the given movement is invalid returns false 
//if it is valid the piece moves and the functions returns true
bool Board::move(Vect ipos, Vect fpos){
    Piece* p = this->getPiece(ipos);
    
    //There should be a piece in the start position
    if(p == NULL) return false;

    //The color of the piece in the start position should be the same as the turn's color
    if(p->getColor() != this->turnColor) return false;

    //The final position should be a possible move from the piece in the start position
    std::vector<Vect> possibleMoves = p->getPossibleMoves(this);
    if(!FOUND(possibleMoves, fpos)) return false;

    //The resulting board should not have a check in the current color king
    Piece* eaten = this->getPiece(fpos);
    this->board[fpos.x][fpos.y] = this->getPiece(ipos);
    if(this->hasCheck(this->turnColor)){
        this->board[ipos.x][ipos.y] = this->getPiece(fpos);
        this->board[fpos.x][fpos.y] = eaten;
        
        return false;
    } 

    //if all the above criteria are met, kills the eaten piece, if there is one,
    //and returns true;
    if(eaten!=NULL) eaten->kill();
    return true;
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
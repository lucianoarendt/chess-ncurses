#include "board.h"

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
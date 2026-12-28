#include "board.h"
#include "pos.h"
#include "pieces/piece.h"
#include "vector"
#include <algorithm>

#define FOUND(vec, item) (std::find(vec.begin(), vec.end(), item) != vec.end())

Board::Board(){
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++)
            this->board[i][j] = NULL;
}

Piece* Board::getPiece(Pos pos){
    if(!validChessPos(pos)) return nullptr;
    return this->board[pos.x][pos.y];
}

void Board::place(Piece *p){
    if(p == nullptr) return;
    this->board[p->getPos().x][p->getPos().y] = p;
}

bool Board::getTurnColor(){
    return this->turnColor;
}


//TO_OPTIMIZE AND TO_REFACTOR
bool Board::isStalemate(){
    for(Piece* p: this->pieces[this->turnColor]){
        for(Pos pMoves: p->getPossibleMoves(this)){
            //The resulting board should not have a check in the current color king
            Piece* captured = this->getPiece(pMoves);
            this->board[pMoves.x][pMoves.y] = p;
            if(!this->hasCheck(this->turnColor)){
                this->board[p->getPos().x][p->getPos().y] = p;
                this->board[pMoves.x][pMoves.y] = captured;
                
                return false;
            } 
            this->board[p->getPos().x][p->getPos().y] = p;
            this->board[pMoves.x][pMoves.y] = captured;
        }
    }

    return false;
}

//if the given movement is invalid returns false 
//if it is valid the piece moves and the functions returns true
bool Board::move(Pos ipos, Pos fpos){
    Piece* p = this->getPiece(ipos);
    
    //There should be a piece in the start position
    if(p == NULL) return false;

    //The color of the piece in the start position should be the same as the turn's color
    if(p->getColor() != this->turnColor) return false;

    //The final position should be a possible move from the piece in the start position
    std::vector<Pos> possibleMoves = p->getPossibleMoves(this);
    if(!FOUND(possibleMoves, fpos)) return false;

    //The resulting board should not have a check in the current color king
    Piece* captured = this->getPiece(fpos);
    this->board[fpos.x][fpos.y] = this->getPiece(ipos);
    if(this->hasCheck(this->turnColor)){
        this->board[ipos.x][ipos.y] = this->getPiece(fpos);
        this->board[fpos.x][fpos.y] = captured;
        
        return false;
    } 

    //if all the above criteria are met, kills the captured piece, if there is one,
    //set the final position of the moved piece and returns true;
    this->getPiece(fpos)->setPos(fpos);
    this->turnColor = !this->turnColor;
    return true;
}

//Returns if there's a check in the king of the given color
bool Board::hasCheck(bool color){
    Pos king = this->pieces[color][0]->getPos();

    for(Piece* p: this->pieces[!color]){
        std::vector<Pos> possibleMoves = p->getPossibleMoves(this);

        if(FOUND(possibleMoves, king)){
            return true;
        }
    }

    return false;
}
#include "board.h"
#include "pos.h"
#include "pieces/piece.h"
#include "vector"
#include <algorithm>

template <typename Container, typename T>
bool found(const Container& vec, const T& item) {
    return std::find(vec.begin(), vec.end(), item) != vec.end();
}

Board::Board(){
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++)
            this->board[i][j] = nullptr;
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
    for(auto& row: this->board){
        for(Piece* p: row){
            if(p != nullptr && p->getColor() == this->turnColor)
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
    }

    return false;
}

Piece* Board::moveBrute(Piece *p, Pos pos){
    Piece* captured = this->board[pos.x][pos.y];

    this->board[pos.x][pos.y] = p;

    this->board[p->getPos().x][p->getPos().y] = nullptr;
    p->setPos(pos);
    
    return captured;
}

void Board::undoMoveBrute(Piece *captured, Pos ipos, Pos fpos){
    Piece* movingPiece = this->getPiece(fpos);
    this->board[ipos.x][ipos.y] = movingPiece;
    this->board[fpos.x][fpos.y] = captured;

    movingPiece->setPos(ipos);
}

//if the given movement is invalid returns false 
//if it is valid the piece moves and the functions returns true
bool Board::move(Pos ipos, Pos fpos){
    Piece* movingPiece = this->getPiece(ipos);
    
    //There should be a piece in the start position
    if(movingPiece == nullptr) return false;

    //The color of the piece in the start position should be the same as the turn's color
    if(movingPiece->getColor() != this->turnColor) return false;

    //The final position should be a possible move from the piece in the start position
    std::vector<Pos> possibleMoves = movingPiece->getPossibleMoves(this);
    if(!found(possibleMoves, fpos)) return false;

    //The resulting board should not have a check in the current color king
    Piece* captured = this->moveBrute(movingPiece, fpos);
    if(this->hasCheck(this->turnColor)){
        this->undoMoveBrute(captured, ipos, fpos);
        
        return false;
    } 

    //if all the above criteria are met, kills the captured piece, if there is one,
    this->turnColor = !this->turnColor;
    return true;
}

//Returns if there's a check in the king of the given color
bool Board::hasCheck(bool color){
    Pos king = this->findKing(color)->getPos();

    for(auto& row: this->board){
        for(Piece* p: row){
            if(p == nullptr) continue;

            std::vector<Pos> possibleMoves = p->getPossibleMoves(this);

            if(found(possibleMoves, king)){
                return true;
            }
        }
    }

    return false;
}

Piece* Board::findKing(bool color){
    for(auto& row: this->board){
        for(Piece* p: row){
            if(p!=nullptr && p->getColor() == color && p->getName() == 'K') 
                return p;
        }
    }
    return nullptr;
}
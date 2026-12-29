#include "board.h"
#include "pos.h"
#include "pieces/piece.h"
#include "vector"
#include <algorithm>
#include <cstdlib>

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

bool Board::hasLegalMoves(){
    for(auto& row: this->board){
        for(Piece* p: row){
            if(p != nullptr && p->getColor() == this->turnColor)
            for(Pos pMoves: p->getPossibleMoves(this)){
                //The resulting board should not have a check in the current color king
                Move m = this->moveBrute(p->getPos(), pMoves);
                if(!this->hasCheck(this->turnColor)){
                    this->undoMoveBrute(m);
                    
                    return true;
                } 
                this->undoMoveBrute(m);
            }
        }
    }

    return false;
}

bool Board::isCheckmate(){
    return (
        !this->hasLegalMoves() &&
        this->hasCheck(this->turnColor)
    );
}

//TO_OPTIMIZE AND TO_REFACTOR
bool Board::isStalemate(){
    return (
        !this->hasLegalMoves() &&
        !this->hasCheck(this->turnColor)
    );
}

bool Board::isEnPassantTarget(const Pos& pos) const {
    return enPassantTarget == pos;
}

bool Board::isEnPassantCapture(Piece *p, Pos to){
    return this->isEnPassantTarget(to) && p->getName() == 'P';
}

Move Board::moveBrute(Pos from, Pos to){
    Pos capturedAt;
    Piece* movingPiece = this->getPiece(from);

    if(isEnPassantCapture(movingPiece, to)){
        capturedAt.x = to.x;
        capturedAt.y = from.y;
    }else{
        capturedAt = to;
    }

    Piece* captured = this->getPiece(capturedAt);

    Move ret{movingPiece, from, to, captured, capturedAt};
    this->board[to.x][to.y] = movingPiece;

    this->board[from.x][from.y] = nullptr;
    if(isEnPassantCapture(movingPiece, to)) this->board[capturedAt.x][capturedAt.y] = nullptr;
    
    movingPiece->setPos(to);
    
    return ret;
}

void Board::undoMoveBrute(Move m){
    this->board[m.to.x][m.to.y] = nullptr;
    this->board[m.from.x][m.from.y] = m.moved;
    this->board[m.capturedAt.x][m.capturedAt.y] = m.captured;



    m.moved->setPos(m.from);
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
    Move move = this->moveBrute(ipos, fpos);
    if(this->hasCheck(this->turnColor)){
        this->undoMoveBrute(move);
        
        return false;
    } 

    enPassantTarget = std::nullopt;
    if(move.moved->getName() == 'P' && abs(move.to.y - move.from.y) == 2)
        enPassantTarget = move.to - Pos(0,move.moved->getColor()?1:-1);

    //Pass the turn to the other color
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
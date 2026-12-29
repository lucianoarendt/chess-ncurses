#include "board.h"
#include "pieces/piece_factory.h"
#include "pos.h"
#include "pieces/piece.h"
#include "vector"
#include <algorithm>
#include <cstdlib>
#include <utility>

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
    return this->board[pos.x][pos.y].get();
}

//The board becomes the owner of the piece and returns a pointer just to look at it
Piece* Board::place(std::unique_ptr<Piece> p){
    if(p == nullptr) return nullptr;
    
    Pos pos = p->getPos();
    this->board[pos.x][pos.y] = std::move(p);

    return this->getPiece(pos);
}

bool Board::getTurnColor(){
    return this->turnColor;
}

bool Board::hasLegalMoves(){
    for(auto& row: this->board){
        for(auto& square: row){
            //moveBrute empties the square, so keep the pointer
            Piece* p = square.get();
            if(p != nullptr && p->getColor() == this->turnColor)
            for(Pos pMoves: p->getPossibleMoves(this)){
                //The resulting board should not have a check in the current color king
                Move m = this->moveBrute(p->getPos(), pMoves);
                if(!this->hasCheck(this->turnColor)){
                    this->undoMoveBrute(std::move(m));
                    
                    return true;
                } 
                this->undoMoveBrute(std::move(m));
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

    //The captured piece leaves the board, but stays alive inside the Move
    std::unique_ptr<Piece> captured = std::move(this->board[capturedAt.x][capturedAt.y]);

    Move ret{movingPiece, from, to, std::move(captured), capturedAt};
    this->board[to.x][to.y] = std::move(this->board[from.x][from.y]);
    
    movingPiece->setPos(to);
    
    return ret;
}

void Board::undoMoveBrute(Move m){
    this->board[m.from.x][m.from.y] = std::move(this->board[m.to.x][m.to.y]);
    this->board[m.capturedAt.x][m.capturedAt.y] = std::move(m.captured);

    m.moved->setPos(m.from);
}

bool Board::move(Pos ipos, Pos fpos){
    return this->move(ipos, fpos, 'Q');
}

//if the given movement is invalid returns false 
//if it is valid the piece moves and the functions returns true
bool Board::move(Pos ipos, Pos fpos, char prom){
    if(prom != 'Q' && prom != 'R' && prom != 'B' && prom != 'N') return false;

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
        this->undoMoveBrute(std::move(move));
        
        return false;
    } 

    enPassantTarget = std::nullopt;
    if(move.moved->getName() == 'P' && abs(move.to.y - move.from.y) == 2)
        enPassantTarget = move.to - Pos(0,move.moved->getColor()?1:-1);

    //do promotion
    if(movingPiece->getName() == 'P' &&
      (movingPiece->getColor() ? (fpos.y==7) : (fpos.y==0))){
        //The pawn is destroyed here: do not use movingPiece or move.moved after this
        this->board[fpos.x][fpos.y] = makePiece(prom, fpos, movingPiece->getColor());

    }
    
    //Pass the turn to the other color
    this->turnColor = !this->turnColor;
    return true;
}

//Returns if there's a check in the king of the given color
bool Board::hasCheck(bool color){
    Pos king = this->findKing(color)->getPos();

    for(auto& row: this->board){
        for(auto& square: row){
            Piece* p = square.get();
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
        for(auto& square: row){
            Piece* p = square.get();
            if(p!=nullptr && p->getColor() == color && p->getName() == 'K') 
                return p;
        }
    }
    return nullptr;
}
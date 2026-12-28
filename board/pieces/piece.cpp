#include "../board.h"
#include "../pos.h"
#include "piece.h"

Piece::Piece(Pos p, bool color, char name, std::vector<Pos> movDirs, bool restrained){
    this->name = name;

    this->pos.x = p.x;
    this->pos.y = p.y;

    this->movDirs = new std::vector<Pos>(movDirs);

    this->color = color;

    this->restrained = restrained;
}

std::vector<Pos> Piece::getDefaultPossibleMoves(Board* board){
    std::vector<Pos> possibleMoves;

    //if the piece is dead there are no possible moves;
    if(!this->isAlive()){
        return possibleMoves;
    }

    for(auto mDir: *this->movDirs){
        Pos currMove;
        int i=1;
        do{ 
            currMove = mDir*(i++) + this->pos;

            if(validChessPos(currMove)){

                Piece* p = board->getPiece(currMove);
                if(p != NULL){ //stops moving in the current direction if finds a piece
                    if(p->color != board->getTurnColor()) //if the piece found is in the oposite side adds the square as a possible move
                        possibleMoves.push_back(currMove);

                    break;
                }

                possibleMoves.push_back(currMove);
            }
        }while(validChessPos(currMove) && !this->restrained);
    }

    return possibleMoves;
}

bool Piece::getColor(){
    return this->color;
}

char Piece::getName(){
    return this->name;
}

void Piece::setPos(Pos pos){
    this->pos = pos;
}

Pos Piece::getPos(){
    return this->pos;
}

void Piece::kill(){
    this->pos = Pos(-1,-1);
}

bool Piece::isAlive(){
    return this->pos.x>=0 && this->pos.y>=0;
}
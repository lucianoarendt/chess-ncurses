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

char Piece::getCode(){
    return this->code;
}

std::vector<Pos> Piece::getDefaultPossibleMoves(Board* board){
    std::vector<Pos> possibleMoves;

    for(auto mDir: *this->movDirs){
        Pos currMove;
        int i=1;
        do{ 
            currMove = mDir*(i++) + this->pos;

            if(validChessPos(currMove)){

                Piece* p = board->getPiece(currMove);
                if(p != nullptr){ //stops moving in the current direction if finds a piece
                    if(p->color != this->color) //if the piece found is in the oposite side adds the square as a possible move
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

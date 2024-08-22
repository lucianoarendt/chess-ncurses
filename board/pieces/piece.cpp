#include "piece.h"

bool validChessPos(Vect pos){
    return !(
        pos.x < 0 || pos.x > 8 || pos.y < 0 || pos.y > 8
    );
}

Vect Vect::operator+(Vect const& obj){
    Vect ret;
    ret.x += obj.x;
    ret.y += obj.y;

    return ret;
};

Vect Vect::operator-(Vect const& obj){
    Vect ret;
    ret.x -= obj.x;
    ret.y -= obj.y;

    return ret;
};

Vect Vect::operator*(int obj){
    Vect ret;
    ret.x *= obj;
    ret.y *= obj;

    return ret;
}

bool Vect::operator==(Vect const& obj){
    return this->x == obj.x && this->y == obj.y;
}
bool Vect::operator!=(Vect const& obj){
    return !(this->x == obj.x && this->y == obj.y);
}

Piece::Piece(Vect p, bool color, char name, std::vector<Vect> movDirs, bool restrained=false){
    this->name = name;

    this->pos.x = p.x;
    this->pos.y = p.y;

    this->movDirs = new std::vector<Vect>(movDirs);

    this->color = color;

    this->restrained = restrained;
}

std::vector<Vect> Piece::getDefaultPossibleMoves(Board* board){
    std::vector<Vect> possibleMoves;

    //if the piece is dead there are no possible moves;
    if(!this->isAlive()){
        return possibleMoves;
    }

    for(auto mDir: *this->movDirs){
        Vect currMove;
        do{ 
            int i=1;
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

void Piece::setPos(Vect pos){
    this->pos = pos;
}

Vect Piece::getPos(){
    return this->pos;
}

void Piece::kill(){
    this->pos = Vect(-1,-1);
}

bool Piece::isAlive(){
    return this->pos.x>=0 && this->pos.y>=0;
}
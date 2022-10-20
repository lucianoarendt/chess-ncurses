#include <ncurses.h>
#include <iostream>
#include <exception>
#include <string>
using namespace std;

class PiecePos{
    private:
        char c;
        int l;
    void validateCol(char c){
        if(c > 'h' || c < 'a') throw "Invalid Column!";
    }
    void validateLine(int l){
        if(l > 8 || l < 1) throw "Linha invalida!";
    }
    public:
    PiecePos(){}
    PiecePos(char c, int l){
        validateCol(c);
        validateLine(l);

        this->c = c;
        this->l = l;
    }
    char getColumn(){
        return this->c;
    }
    int getLine(){
        return this->l;
    }
    void setColumn(char c){
        validateCol(c);
        this->c = c;
    }
    void setLine(int l){
        validateLine(l);
        this->l = l;
    }

    //
    void getIndex(int *i, int *j){
        *i = this->l - 1;
        *j = this->c - 'a';
    }
};

class Piece{
    protected:
        PiecePos pos;
    public:
    virtual bool movePiece(PiecePos p);
};

class Pawn : public Piece{
    private:
        bool firstMove = true;
    public:
    bool movePiece(PiecePos p){
        bool moveu = false;
        if(firstMove){
            int l = this->pos.getLine();

        }
    }
};


int main(){
    try{
        PiecePos p =  *new PiecePos();
    
        p.setColumn('i');
    }catch(string err){
        cout << err;
    }
    return 0;
}
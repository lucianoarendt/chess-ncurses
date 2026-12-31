#include "fen.h"
#include "board/board.h"
#include "pieces/piece_factory.h"
#include "pos.h"
#include <cctype>
#include <string>
#include <memory>
#include <utility>
#include <stdexcept>


Board boardFromFen(const std::string& fen){
    Board board = Board();

    int y = 7;
    int x = 0;

    for(size_t i = 0; i < fen.size(); ++i){
        char pc = fen[i];

        if(pc == ' ') break;

        if(pc == '/'){
            x = 0;
            y -= 1;
            continue;
        }

        if(std::isdigit(pc)){
            x += pc - '0';
            continue;
        }

        if(!validChessPos(Pos(x,y)))
            throw std::invalid_argument("Piece out of bounds");

        std::unique_ptr<Piece> p = makePiece(std::toupper(pc), Pos(x,y), std::isupper(pc));
        board.place(std::move(p));
        x++;
    }

    return board;
}

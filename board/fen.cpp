#include "fen.h"
#include "board/board.h"
#include "board/castling.h"
#include "pieces/piece_factory.h"
#include "pos.h"
#include <cctype>
#include <memory>
#include <utility>
#include <stdexcept>
#include <sstream>

Board boardFromFen(const std::string& fen){
    std::istringstream fields(fen);
    std::string pieces, turn, cr;
    fields >> pieces >> turn >> cr; // each >> reads up to the next space

    CastlingRights castlingRights = CastlingRights().none();
    for(char c : cr){
        if(c == '-') break;

        CastlingSide side;
        if(std::toupper(c) == 'K') side = CastlingSide::King;
        else if (std::toupper(c) == 'Q') side = CastlingSide::Queen;
        else throw std::invalid_argument("Invalid castling side");

        castlingRights.allow(std::isupper(c), side);
    }

    Board board = Board(turn[0]=='w', castlingRights);

    int y = 7;
    int x = 0;

    for(size_t i = 0; i < pieces.size(); ++i){
        char pc = pieces[i];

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

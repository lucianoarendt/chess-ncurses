#include "fen.h"
#include "board/board.h"
#include "board/castling.h"
#include "pieces/piece_factory.h"
#include "pos.h"
#include <cctype>
#include <cstddef>
#include <memory>
#include <utility>
#include <stdexcept>
#include <sstream>
#include <optional>

Board boardFromFen(const std::string& fen){
    std::istringstream fields(fen);
    std::string pieces, turn, cr, ept;
    fields >> pieces >> turn >> cr >> ept; // each >> reads up to the next space

    CastlingRights castlingRights = CastlingRights().none();
    for(char c : cr){
        if(c == '-') break;

        CastlingSide side;
        if(std::toupper(c) == 'K') side = CastlingSide::King;
        else if (std::toupper(c) == 'Q') side = CastlingSide::Queen;
        else throw std::invalid_argument("Invalid castling side");

        castlingRights.allow(std::isupper(c), side);
    }

    // en passant target logic
    std::optional<Pos> enPassantTarget;
    if(ept == "-"){
        enPassantTarget = std::nullopt;
    }else{
        if(ept.length() != 2) throw std::invalid_argument("Invalid En Passant Target");
        Pos epPos = Pos(ept[0] - 'a', ept[1] - '0' -1);
        if(!validChessPos(epPos)) throw std::invalid_argument("En Passant Target position out of bounds");

        enPassantTarget = epPos;
    }

    bool bturn = turn[0]=='w';
    Board board = Board(bturn, castlingRights, enPassantTarget);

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

    if(enPassantTarget.has_value()){
        if(enPassantTarget.value().y != (bturn?5:2))
            throw std::invalid_argument("Invalid En Passant Target");

        Piece* eptPiece = board.getPiece(enPassantTarget.value() + Pos(0,bturn?-1:1));
        if(eptPiece == nullptr)
            throw std::invalid_argument("Invalid En Passant Target");
        
        if(eptPiece->getName() != 'P')
            throw std::invalid_argument("Invalid En Passant Target");
        
        if(eptPiece->getColor() == bturn)
            throw std::invalid_argument("Invalid En Passant Target");

        if(board.getPiece(enPassantTarget.value() + Pos(0, bturn ? 1 : -1)) != nullptr
          || board.getPiece(enPassantTarget.value()) != nullptr)
            throw std::invalid_argument("Invalid En Passant Target");
    }
    
    return board;
}

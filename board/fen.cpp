#include "fen.h"
#include "board/board.h"
#include "board/castling.h"
#include "pieces/piece.h"
#include "pieces/piece_factory.h"
#include "pos.h"
#include <cctype>
#include <optional>
#include <sstream>
#include <stdexcept>

static bool parseTurn(const std::string& text){
    if(text == "w") return true;
    if(text == "b") return false;

    throw std::invalid_argument("Turn must be w or b");
}

static CastlingRights parseCastlingRights(const std::string& text){
    CastlingRights rights = CastlingRights::none();
    if(text == "-") return rights;

    for(unsigned char c : text){
        CastlingSide side;
        if(std::toupper(c) == 'K') side = CastlingSide::King;
        else if(std::toupper(c) == 'Q') side = CastlingSide::Queen;
        else throw std::invalid_argument("Invalid castling side");

        rights.allow(std::isupper(c), side);
    }

    return rights;
}

static std::optional<Pos> parseEnPassantTarget(const std::string& text){
    if(text == "-") return std::nullopt;

    if(text.length() != 2) throw std::invalid_argument("En passant target must be a square, like d6");

    const Pos target(text[0] - 'a', text[1] - '1');
    if(!validChessPos(target)) throw std::invalid_argument("En passant target is out of bounds");

    return target;
}

static void placePieces(Board& board, const std::string& text){
    int x = 0;
    int y = 7;

    for(unsigned char c : text){
        if(c == '/'){
            // a slash ends the rank, so the rank must be complete
            if(x != 8) throw std::invalid_argument("Every rank must have 8 squares");

            x = 0;
            y -= 1;
            continue;
        }

        if(std::isdigit(c)){
            x += c - '0';
            continue;
        }

        if(!validChessPos(Pos(x, y)))
            throw std::invalid_argument("Piece out of bounds");

        board.place(makePiece(std::toupper(c), Pos(x, y), std::isupper(c)));
        x++;
    }

    if(x != 8 || y != 0) throw std::invalid_argument("Board must have 8 ranks of 8 squares");
}

static void checkEnPassantTarget(Board& board, Pos target){
    const bool isWhiteTurn = board.getTurnColor();
    const Pos pawnStep(0, isWhiteTurn ? -1 : 1); // the way the enemy pawn moves

    if(target.y != (isWhiteTurn ? 5 : 2))
        throw std::invalid_argument("En passant target is on the wrong rank for this turn");

    Piece* pawn = board.getPiece(target + pawnStep);
    if(pawn == nullptr || pawn->getName() != 'P' || pawn->getColor() == isWhiteTurn)
        throw std::invalid_argument("No enemy pawn in front of the en passant target");

    if(board.getPiece(target) != nullptr || board.getPiece(target - pawnStep) != nullptr)
        throw std::invalid_argument("The pawn could not have jumped over the en passant target");
}

Board boardFromFen(const std::string& fen){
    std::istringstream fields(fen);
    std::string pieces, turn, castling, enPassant;

    if(!(fields >> pieces >> turn >> castling >> enPassant))
        throw std::invalid_argument("FEN must have pieces, turn, castling and en passant");

    const std::optional<Pos> enPassantTarget = parseEnPassantTarget(enPassant);

    Board board(parseTurn(turn), parseCastlingRights(castling), enPassantTarget);
    placePieces(board, pieces);

    if(enPassantTarget) checkEnPassantTarget(board, *enPassantTarget);

    return board;
}

#ifndef _NCC_BOARD_
#define _NCC_BOARD_
#include "pos.h"
#include <optional>
#include <memory>
#include "move.h"
#include "castling.h"

class Piece;

class Board{
private:
    std::unique_ptr<Piece> board[8][8]; //the board owns its pieces

    bool turnColor = 1;
    Piece* findKing(bool color);
    Move moveBrute(Pos from, Pos to);
    void undoMoveBrute(Move m);

    std::optional<Pos> enPassantTarget;
    bool isEnPassantCapture(Piece* p, Pos to);
    bool hasLegalMoves();

    // canCastle only asks and castle only acts, so a refused castling has nothing to undo
    CastlingRights castlingRights;
    bool canCastle(const Castling& castling);
    Move castle(const Castling& castling);
    bool wouldBeInCheck(Pos from, Pos to);

    bool isValidMove(Pos from, Pos to);
    bool isValidPromotion(char promotion) const;

    void updateEnPassant(const Move& move);
    void promotePawn(Pos pos, char promotion);
public:
    explicit Board(bool turnColor = true, CastlingRights cr = CastlingRights(), std::optional<Pos> ept = std::nullopt);
    Piece* getPiece(Pos pos);
    Piece* place(std::unique_ptr<Piece> p);
    bool move(Pos ipos, Pos fpos, char prom = 'Q');
    bool hasCheck(bool color);
    bool isStalemate();
    bool isCheckmate();
    bool getTurnColor();

    bool isEnPassantTarget(const Pos& pos) const;
};

#endif
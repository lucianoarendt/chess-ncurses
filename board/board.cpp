#include "board.h"
#include "board/castling.h"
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

Board::Board(bool turnColor, CastlingRights cr, std::optional<Pos> ept){
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++)
            this->board[i][j] = nullptr;

    this->turnColor = turnColor;
    this->castlingRights = cr;
    this->enPassantTarget = ept;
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

// Castling can be ignored here: when it is legal, the king's single step to
// the square it crosses is legal too, so there is already another legal move.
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

// Answers "is this castling legal?" and leaves the board as it was
bool Board::canCastle(const Castling& castling) {
    if (!castlingRights.has(castling.color, castling.side))
        return false;

    // The rights do not know the pieces: the corner may be empty in a custom position
    Piece* rook = getPiece(castling.rookFrom);
    if (rook == nullptr || rook->getName() != 'R' || rook->getColor() != castling.color)
        return false;

    const int direction = castling.rookFrom.x > castling.kingFrom.x ? 1 : -1;
    for (int x = castling.kingFrom.x + direction; x != castling.rookFrom.x; x += direction)
        if (getPiece(Pos(x, castling.kingFrom.y)) != nullptr)
            return false;

    // The king cannot leave, cross or reach an attacked square. The rook can.
    return !hasCheck(castling.color) &&
           !wouldBeInCheck(castling.kingFrom, castling.rookTo) &&
           !wouldBeInCheck(castling.kingFrom, castling.kingTo);
}

// Returns the king's half, so Board::move can treat it like any other move
Move Board::castle(const Castling& castling) {
    moveBrute(castling.rookFrom, castling.rookTo);
    return moveBrute(castling.kingFrom, castling.kingTo);
}

// Tries the move, looks at the mover's king and takes the move back
bool Board::wouldBeInCheck(Pos from, Pos to) {
    const bool color = getPiece(from)->getColor();

    Move attempt = moveBrute(from, to);
    const bool inCheck = hasCheck(color);
    undoMoveBrute(std::move(attempt));

    return inCheck;
}

//if the given movement is invalid returns false 
//if it is valid the piece moves and the functions returns true
bool Board::move(Pos from, Pos to, char promotion) {
    Piece* piece = getPiece(from);
    
    if (piece == nullptr)
        return false;

    // This check came from isValidMove: castling needs it too
    if (piece->getColor() != turnColor)
        return false;

    std::optional<Castling> castling;
    if (piece->getName() == 'K')
        castling = Castling::fromKingMove(turnColor, from, to);

    // Every refusal happens before the board changes, so from here on both
    // kinds of move share the same path and there is nothing to undo
    if (castling) {
        if (!canCastle(*castling))
            return false;
    } else if (!isValidMove(from, to) || wouldBeInCheck(from, to)) {
        return false;
    }

    const bool isPromotion =
        piece->getName() == 'P' &&
        (piece->getColor() ? to.y == 7 : to.y == 0);

    if (isPromotion && !isValidPromotion(promotion))
        return false;

    Move move = castling ? castle(*castling) : moveBrute(from, to);

    updateEnPassant(move);
    castlingRights.update(from, to);

    if (isPromotion)
        promotePawn(to, promotion);

    turnColor = !turnColor;

    return true;
}

bool Board::isValidMove(Pos from, Pos to) {
    Piece* piece = getPiece(from);

    const auto possibleMoves = piece->getPossibleMoves(this);

    return found(possibleMoves, to);
}

bool Board::isValidPromotion(char promotion) const {
    return promotion == 'Q' ||
           promotion == 'R' ||
           promotion == 'B' ||
           promotion == 'N';
}

void Board::updateEnPassant(const Move& move) {
    enPassantTarget = std::nullopt;

    if (move.moved->getName() != 'P')
        return;

    if (std::abs(move.to.y - move.from.y) != 2)
        return;

    const int direction = move.moved->getColor() ? 1 : -1;

    enPassantTarget = move.to - Pos(0, direction);
}

void Board::promotePawn(Pos pos, char promotion) {
    Piece* pawn = getPiece(pos);
    const bool color = pawn->getColor();

    board[pos.x][pos.y] = makePiece(promotion, pos, color);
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
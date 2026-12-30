#include "board.h"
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

Board::Board(){
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++)
            this->board[i][j] = nullptr;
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

bool Board::isCastling(Piece* king, Pos to) {
    if (king == nullptr || king->getName() != 'K')
        return false;

    const bool color = king->getColor();
    const Pos kingPos = king->getPos();

    // King must be on its initial square
    if (kingPos != (color ? Pos(4, 0) : Pos(4, 7)))
        return false;

    if (to.y != kingPos.y)
        return false;

    const bool kingSide = to == (color ? Pos(6, 0) : Pos(6, 7));
    const bool queenSide = to == (color ? Pos(2, 0) : Pos(2, 7));

    if (!kingSide && !queenSide)
        return false;

    // Check whether the king or corresponding rook has moved
    if (kingSide && ksCastleMoved[color])
        return false;

    if (queenSide && qsCastleMoved[color])
        return false;

    // Check the squares between the king and the rook
    const int direction = kingSide ? 1 : -1;

    for (int x = kingPos.x + direction;
         x != (kingSide ? 7 : 0);
         x += direction) {

        if (getPiece(Pos(x, kingPos.y)) != nullptr)
            return false;
    }

    // Check whether the rook exists and has the correct color
    Piece* rook = getPiece(Pos(kingSide ? 7 : 0, kingPos.y));

    if (rook == nullptr ||
        rook->getName() != 'R' ||
        rook->getColor() != color)
        return false;

    return true;
}

bool Board::executeCastling(Pos from, Pos to) {
    const bool kingSide = to.x > from.x;

    Pos rookFrom = {
        kingSide ? 7 : 0,
        from.y
    };

    Pos rookTo = {
        kingSide ? 5 : 3,
        from.y
    };

    Move kingMove = moveBrute(from, to);
    Move rookMove = moveBrute(rookFrom, rookTo);

    if (hasCheck(turnColor)) {
        undoMoveBrute(std::move(rookMove));
        undoMoveBrute(std::move(kingMove));
        return false;
    }

    updateCastlingRights(kingMove);
    updateCastlingRights(rookMove);

    updateEnPassant(kingMove);

    turnColor = !turnColor;

    return true;
}

//if the given movement is invalid returns false 
//if it is valid the piece moves and the functions returns true
bool Board::move(Pos from, Pos to, char promotion) {
    Piece* piece = getPiece(from);
    
    if (piece == nullptr)
        return false;

    if(this->isCastling(piece, to)){
        this->executeCastling(from, to);
        return true;
    }

    if (!isValidMove(from, to))
        return false;


    const bool isPromotion =
        piece->getName() == 'P' &&
        (piece->getColor() ? to.y == 7 : to.y == 0);

    if (isPromotion && !isValidPromotion(promotion))
        return false;

    Move move = moveBrute(from, to);

    if (hasCheck(turnColor)) {
        undoMoveBrute(std::move(move));
        return false;
    }

    updateEnPassant(move);
    updateCastlingRights(move);

    if (isPromotion)
        promotePawn(to, promotion);

    turnColor = !turnColor;

    return true;
}

bool Board::isValidMove(Pos from, Pos to) {
    Piece* piece = getPiece(from);

    if (piece->getColor() != turnColor)
        return false;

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

void Board::updateCastlingRights(const Move& move) {
    const char piece = move.moved->getName();
    bool color = move.moved->getColor();

    if (piece == 'K') {
        ksCastleMoved[color] = true;
        qsCastleMoved[color] = true;
        return;
    }

    if (piece == 'R') {
        if (move.from.x == 7)
            ksCastleMoved[color] = true;

        if (move.from.x == 0)
            qsCastleMoved[color] = true;
    }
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
#ifndef _PIECE_FACTORY_
#define _PIECE_FACTORY_
#include <memory>
#include "piece.h"

std::unique_ptr<Piece> makePiece(char name, Pos pos, bool color);

#endif
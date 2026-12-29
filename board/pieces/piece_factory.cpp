#include "piece_factory.h"

#include "king.h"
#include "queen.h"
#include "rook.h"
#include "bishop.h"
#include "knight.h"
#include "pawn.h"

#include <unordered_map>
#include <stdexcept>

using PieceCreator = std::unique_ptr<Piece>(*)(Pos, bool);

static const std::unordered_map<char, PieceCreator> creators = {
    {'P', [](Pos p, bool c) -> std::unique_ptr<Piece> {
        return std::make_unique<Pawn>(p, c);
    }},
    {'K', [](Pos p, bool c) -> std::unique_ptr<Piece> {
        return std::make_unique<King>(p, c);
    }},
    {'Q', [](Pos p, bool c) -> std::unique_ptr<Piece> {
        return std::make_unique<Queen>(p, c);
    }},
    {'R', [](Pos p, bool c) -> std::unique_ptr<Piece> {
        return std::make_unique<Rook>(p, c);
    }},
    {'B', [](Pos p, bool c) -> std::unique_ptr<Piece> {
        return std::make_unique<Bishop>(p, c);
    }},
    {'N', [](Pos p, bool c) -> std::unique_ptr<Piece> {
        return std::make_unique<Knight>(p, c);
    }}
};

std::unique_ptr<Piece> makePiece(char name, Pos pos, bool color) {
    auto it = creators.find(name);

    if (it == creators.end())
        throw std::invalid_argument("Unknown piece name");

    return it->second(pos, color);
}
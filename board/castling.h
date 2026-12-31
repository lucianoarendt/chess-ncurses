#ifndef _NCC_CASTLING_
#define _NCC_CASTLING_
#include <optional>
#include "pos.h"

// The castling rules that need only squares live here, so Board keeps
// just the part that depends on the pieces. This file knows Pos and nothing else.
enum class CastlingSide { King, Queen };

// The squares of one castling move
struct Castling {
    bool color;
    CastlingSide side;
    Pos kingFrom, kingTo;
    Pos rookFrom, rookTo; //rookTo is also the square the king crosses

    static Castling of(bool color, CastlingSide side);

    //Empty if this king move is not a castling
    static std::optional<Castling> fromKingMove(bool color, Pos from, Pos to);
};

// Who may still castle. A plain value without pointers: easy to copy,
// to save in a move history or to fill from a FEN string later.
class CastlingRights {
private:
    bool allowed[2][2] = {{true, true}, {true, true}}; //[color][side]
public:
    bool has(bool color, CastlingSide side) const;
    void update(Pos from, Pos to);
    static CastlingRights none();                // nobody can castle
    void allow(bool color, CastlingSide side);   // gives one right back
};

#endif

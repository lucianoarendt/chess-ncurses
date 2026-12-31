#include "castling.h"

// The only place that knows the castling squares. The columns are the
// same for both colors, only the rank changes.
Castling Castling::of(bool color, CastlingSide side) {
    const int rank = color ? 0 : 7;

    if (side == CastlingSide::King)
        return {color, side, Pos(4, rank), Pos(6, rank), Pos(7, rank), Pos(5, rank)};

    return {color, side, Pos(4, rank), Pos(2, rank), Pos(0, rank), Pos(3, rank)};
}

std::optional<Castling> Castling::fromKingMove(bool color, Pos from, Pos to) {
    for (CastlingSide side : {CastlingSide::King, CastlingSide::Queen}) {
        const Castling castling = Castling::of(color, side);

        if (from == castling.kingFrom && to == castling.kingTo)
            return castling;
    }

    return std::nullopt;
}

bool CastlingRights::has(bool color, CastlingSide side) const {
    return allowed[color][static_cast<int>(side)];
}

// Looks at squares instead of pieces: a move that leaves a home square
// means the king or the rook moved, and a move that lands on one means the rook
// was captured. One rule covers every case, and other ranks never match.
void CastlingRights::update(Pos from, Pos to) {
    for (bool color : {true, false}) {
        for (CastlingSide side : {CastlingSide::King, CastlingSide::Queen}) {
            const Castling castling = Castling::of(color, side);

            for (const Pos& home : {castling.kingFrom, castling.rookFrom})
                if (from == home || to == home)
                    allowed[color][static_cast<int>(side)] = false;
        }
    }
}

CastlingRights CastlingRights::none(){
    CastlingRights ret = CastlingRights();

    for(bool color: {true, false}){
        for(CastlingSide side: {CastlingSide::King, CastlingSide::Queen}){
            ret.allowed[color][static_cast<int>(side)] = false;
        }
    }

    return ret;
}   
           // nobody can castle
void CastlingRights::allow(bool color, CastlingSide side){ // gives one right back
    this->allowed[color][static_cast<int>(side)] = true;

}
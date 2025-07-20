#ifndef __PAWN_H__
#define __PAWN_H__
#include "piece.h"

#endif

class Pawn : public Piece
{
    bool firstMove;
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) const override;
    bool canEnPassant(Position pos, const Board &b) const;
    bool canPromote(Position pos) const;
};

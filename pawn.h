#ifndef __PAWN_H__
#define __PAWN_H__
#include "piece.h"

#endif

class Pawn : public Piece
{
    int movecounter = 0;
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) override;
    bool canEnPassant(Position pos, const Board &b) const;
    bool canPromote(Position pos) const;
    int getMoveCounter();
};

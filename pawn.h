#ifndef __PAWN_H__
#define __PAWN_H__
#include "piece.h"

#endif

class Pawn : public Piece
{
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) override;
    bool canEnPassant(Position from, Position to, const Board &b) const;
    bool canPromote(Position pos) const;

public:
    Pawn(Colour colour);
};

Colour opposeColour(const Colour c);

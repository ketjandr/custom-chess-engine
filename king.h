#ifndef __KING_H__
#define __KING_H__
#include "board.h"
#include "piece.h"

class King : public Piece
{
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) override;
    bool canCastle(Position from, Position to, const Board &b) const;

public:
    King(Colour colour);
};

#endif

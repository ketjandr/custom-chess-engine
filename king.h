#ifndef __KING_H__
#define __KING_H__
#include "piece.h"

class King : public Piece
{
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) override;

public:
    King(Colour colour);
};

#endif

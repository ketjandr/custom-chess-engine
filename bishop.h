#ifndef __BISHOP_H__
#define __BISHOP_H__
#include "piece.h"

class Bishop : public Piece
{
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) override;

public:
    Bishop(Colour colour);
};

#endif

#ifndef __ROOK_H__
#define __ROOK_H__
#include "piece.h"

class Rook : public Piece
{
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) override;

public:
    Rook(Colour colour);
};

#endif

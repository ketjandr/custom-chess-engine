#ifndef __KNIGHT_H__
#define __KNIGHT_H__
#include "board.h"
#include "piece.h"

class Knight : public Piece
{
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) override;

public:
    Knight(Colour colour);
};

#endif

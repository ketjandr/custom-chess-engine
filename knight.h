#ifndef __KNIGHT_H__
#define __KNIGHT_H__
#include "board.h"
#include "piece.h"

class Knight : public Piece
{
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) const override;

public:
    Knight(Colour colour);
    std::unique_ptr<Piece> clone() const override;
};

#endif

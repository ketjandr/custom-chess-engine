#ifndef __BISHOP_H__
#define __BISHOP_H__
#include "board.h"
#include "piece.h"

class Bishop : public Piece
{
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) const override;

public:
    Bishop(Colour colour);
    std::unique_ptr<Piece> clone() const override;
};

#endif

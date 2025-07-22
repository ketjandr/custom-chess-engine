#ifndef __QUEEN_H__
#define __QUEEN_H__
#include "board.h"
#include "piece.h"

class Queen : public Piece
{
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) const override;

public:
    Queen(Colour colour);
    std::unique_ptr<Piece> clone() const override;
};

#endif

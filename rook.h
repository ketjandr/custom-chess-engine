#ifndef __ROOK_H__
#define __ROOK_H__
#include "piece.h"
#include "board.h"

class Rook : public Piece
{
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) const override;
    bool canCastle(Position from, Position to, const Board &b) const;

public:
    Rook(Colour colour);
    std::unique_ptr<Piece> clone() const override;
};

#endif

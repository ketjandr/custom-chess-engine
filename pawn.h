#ifndef __PAWN_H__
#define __PAWN_H__
#include "board.h"
#include "piece.h"

class Pawn : public Piece
{
    int TwoStep_MoveCounter = 0;
    std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) const override;
    bool canEnPassant(Position from, Position to, const Board &b) const;
    bool canPromote(Position pos) const;

public:
    Pawn(Colour colour);
    std::unique_ptr<Piece> clone() const override;
    int getTwoStep_MoveCounter() const;
    void setTwoStep_MoveCounter(int movecounter);
};

#endif

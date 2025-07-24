#ifndef COMPPLAYER_H
#define COMPPLAYER_H

#include "player.h"
#include "board.h"
#include <map>
#include <vector>

class CompPlayer : public Player
{
    std::map<Piece *, int> pieces;
    std::vector<Position> positions;

protected:
    virtual void setCurrentMoveImpl(const Board &board) = 0;

public:
    CompPlayer(Colour colour, const Board &b);
    Move getMove(const Board &b) override;
};

#endif

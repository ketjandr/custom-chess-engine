#ifndef COMPPLAYER_H
#define COMPPLAYER_H

#include "player.h"
#include "board.h"
#include <map>
#include <vector>

class CompPlayer : public Player
{
protected:
    std::map<int, Piece *> pieces;
    std::vector<Position> positions;
    virtual Move getMoveImpl(const Board &b) = 0;

public:
    CompPlayer(Colour colour, const Board &b);
    Move getMove(const Board &b) override;
};

#endif

#ifndef PLAYER_H
#define PLAYER_H

#include "chessutils.h"
#include "move.h"
#include "board.h"

class Player {
protected:
    Colour colour;

public:
    Player(Colour colour);
    virtual ~Player() = default;

    Colour getColour() const;

    // All players (human/computer) must implement this to decide their next move
    virtual Move getMove(const Board &b) = 0;
};

#endif

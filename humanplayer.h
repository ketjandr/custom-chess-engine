#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H

#include "player.h"

class HumanPlayer : public Player {
public:
    HumanPlayer(Colour colour);
    Move getMove(const Board &b) override;
};

#endif

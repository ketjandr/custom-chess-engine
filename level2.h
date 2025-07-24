#ifndef LEVEL2_H
#define LEVEL2_H

#include "compplayer.h"

class Level2 : public CompPlayer
{
protected:
    Move getMoveImpl(const Board &b) override;

public:
    Level2(Colour colour, const Board &b);
};

#endif

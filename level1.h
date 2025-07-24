#ifndef LEVEL1_H
#define LEVEL1_H

#include "compplayer.h"

class Level1 : public CompPlayer
{
protected:
    Move getMoveImpl(const Board &b) override;

public:
    Level1(Colour colour, const Board &b);
};

#endif

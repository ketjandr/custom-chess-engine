#ifndef LEVEL3_H
#define LEVEL3_H

#include "compplayer.h"

class Level3 : public CompPlayer
{
protected:
    Move getMoveImpl(const Board &b) override;

public:
    Level3(Colour colour, const Board &b);
};

#endif

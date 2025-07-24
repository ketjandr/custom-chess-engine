#ifndef LEVEL1_H
#define LEVEL1_H

#include "compplayer.h"

class Level1 : public CompPlayer
{
protected:
    void setCurrentMoveImpl(const Board &board) override;

public:
    Level1(Colour colour, const Board &b);
};

#endif

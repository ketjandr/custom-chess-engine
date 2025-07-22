#ifndef LEVEL2_H
#define LEVEL2_H

#include "compplayer.h"

class Level2 : public CompPlayer {
protected:
    void setCurrentMoveImpl(const Board &board) override;

public:
    Level2(Colour colour);
};

#endif

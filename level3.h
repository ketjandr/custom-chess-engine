#ifndef LEVEL3_H
#define LEVEL3_H

#include "compplayer.h"

class Level3 : public CompPlayer {
protected:
    void setCurrentMoveImpl(const Board &board) override;

public:
    Level3(Colour colour);
};

#endif

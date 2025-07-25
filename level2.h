#ifndef LEVEL2_H
#define LEVEL2_H

#include "compplayer.h"

class Level2 : public CompPlayer
{
    double weightCaptureCheck = 0.4;
    double weightCapture = 0.25;
    double weightCheck = 0.25;
    double weightOther = 0.1;

protected:
    Move getMoveImplHelp(std::vector<PieceMove> &mymoves);
    Move getMoveImpl(const Board &b) override;

public:
    Level2(Colour colour, const Board &b);
};

#endif

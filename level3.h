#ifndef LEVEL3_H
#define LEVEL3_H

#include "compplayer.h"

class Level3 : public CompPlayer
{
    double weightAvoidCapture_Capture_Check = 0.3;
    double weightAvoidCapture_Capture = 0.15;
    double weightAvoidCapture_Check = 0.15;
    double weightCapture_Check = 0.15;
    double weightAvoidCapture = 0.07;
    double weightCapture = 0.07;
    double weightCheck = 0.07;
    double weightOther = 0.04;

protected:
    Move getMoveImplHelp(std::vector<PieceMove> &mymoves);
    Move getMoveImpl(const Board &b) override;

public:
    Level3(Colour colour, const Board &b);
};

#endif

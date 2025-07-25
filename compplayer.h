#ifndef COMPPLAYER_H
#define COMPPLAYER_H

#include "player.h"
#include "board.h"
#include <map>
#include <vector>

class CompPlayer : public Player
{
protected:
    std::map<int, Piece *> pieces;
    std::vector<Position> positions;
    virtual Move getMoveImpl(const Board &b) = 0;
    void refreshPieces(const Board &b);

public:
    CompPlayer(Colour colour, const Board &b);
    Move getMove(const Board &b) override;
    bool isUnderAttack(const Position &pos, const Board &b); // Helper Function for Avoid Capture
    bool isActionCheck(const Position &from, LegalMove &lm, const Board &b);
    bool isAction_AvoidCapture(const Position &from, LegalMove &lm, const Board &b);
    void classifyLegalMove(const Position &from, LegalMove &lm, const Board &b);
};

#endif

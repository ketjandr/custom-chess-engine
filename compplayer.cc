#include "compplayer.h"

CompPlayer::CompPlayer(Colour colour) : Player{colour} {}

Move CompPlayer::getMove(const Board &b) {
    setCurrentMoveImpl(b);
    return currentMove;
}

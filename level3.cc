#include "level3.h"

Level3::Level3(Colour colour, const Board &b) : CompPlayer{colour, b} {}

void Level3::setCurrentMoveImpl(const Board &b) {
    // TODO: Implement even smarter strategy (capture-aware, defense-aware, etc.)
}

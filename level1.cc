#include "level1.h"
#include <cstdlib> // rand
#include <ctime>

Level1::Level1(Colour colour, const Board &b) : CompPlayer(colour, b)
{
    // std::srand(std::time(nullptr)); // Optional: seed RNG once per program run
}

void Level1::setCurrentMoveImpl(const Board &board)
{
    // Placeholder logic: pick a random legal move from all available moves
}

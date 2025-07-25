#include "level2.h"
#include <random>

Level2::Level2(Colour colour, const Board &b) : CompPlayer(colour, b)
{
    std::random_device rd;
    std::mt19937 gen(rd());

    // Weights for outcomes 0, 1, and 2
    std::vector<double> weights = {0.1, 0.3, 0.6};

    // Create the weighted distribution
    std::discrete_distribution<> dist(weights.begin(), weights.end());
}

Move Level2::getMoveImpl(const Board &b)
{
    int numPieces = pieces.size();
    for (int i = 0; i < numPieces; ++i)
    {
    }
}

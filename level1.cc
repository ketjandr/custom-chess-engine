#include "level1.h"
#include <cstdlib> // rand
#include <ctime>
#include <random>
#include <iostream>

Level1::Level1(Colour colour, const Board &b) : CompPlayer(colour, b)
{
    // std::srand(std::time(nullptr)); // Optional: seed RNG once per program run
}

Move Level1::getMoveImpl(const Board &b)
{
    std::cout << "runs" << "\n";
    Move m;

    // if pieces has size 0
    if (pieces.size() == 0)
    {
        return m;
    }

    while (true)
    {
        std::cout << "runs inside" << "\n";
        // randomly choose which piece
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dist(0, pieces.size() - 1); // Range: 0 to last pieces index
        int randIndex = dist(gen);

        // from position of the piece
        Position from = positions.at(randIndex);

        // obtain all possible legal moves for that piece
        auto mylegalmoves = pieces[randIndex]->getLegalMoves(from, b);

        // if there are no legal moves for that piece
        if (mylegalmoves.size() == 0)
        {
            continue;
        }

        // Otherwise, randomly select the legal move to be used
        std::random_device rd2;
        std::mt19937 gen2(rd2());
        std::uniform_int_distribution<> dist2(0, mylegalmoves.size() - 1); // Range: 0 to last legal moves index
        int randMove = dist2(gen2);

        // update move m
        m.from = from;
        m.to = mylegalmoves.at(randMove).to;

        // (extra case: legal move is a promotion)
        if (mylegalmoves.at(randMove).activity == Activity::Promotion)
        {
            // randomly select which piece to promote to
            std::random_device rd3;
            std::mt19937 gen3(rd3());
            std::uniform_int_distribution<> dist3(0, 3); // Range: 0 to 3
            std::vector<char> promotions = {'Q', 'N', 'R', 'B'};
            char randPromote = promotions.at(dist3(gen3));

            // update promote_to in move m
            m.promote_to = charToPieceType(randPromote);
        }

        // return
        return m;
    }
}

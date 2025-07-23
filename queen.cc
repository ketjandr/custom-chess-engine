#include "queen.h"
#include <stdlib.h>

Queen::Queen(Colour colour) : Piece{colour, PieceType::Queen} {}

std::vector<LegalMove> Queen::getLegalMovesImpl(const Position &from, const Board &b) const
{
    std::vector<LegalMove> mylegalmoves;
    Position towards;

    for (int i = -1; i <= 1; ++i)
    {
        for (int j = -1; j <= 1; ++j)
        {
            int step = 1; // how many cells to go in that direction
            int newrow = from.row + step * i;
            int newcol = from.col + step * j;
            towards = Position{newrow, newcol};

            // loop through all possible cell destinations in that direction
            while ((0 <= newrow && newrow < 8) &&
                   (0 <= newcol && newcol < 8) &&
                   !(i == 0 && j == 0))
            {
                // Initialize legal move m
                LegalMove m;

                // If there is no piece in destination
                if (!b.getPiece(towards))
                {
                    m.to = towards;
                    mylegalmoves.emplace_back(m);
                }

                // If there is a piece in destination and of opposite colour
                else if (b.getPiece(towards)->getColour() == opposeColour(colour))
                {
                    m.to = towards;
                    m.activity = Activity::Capture;
                    mylegalmoves.emplace_back(m);
                    break;
                }

                // If there is a piece in destination and of my colour
                else
                {
                    break;
                }

                // update step
                ++step;

                // update the new row and new column to check
                newrow = from.row + step * i;
                newcol = from.col + step * j;
                towards = Position{newrow, newcol};
            }
        }
    }
    return mylegalmoves;
}

std::unique_ptr<Piece> Queen::clone() const
{
    return std::make_unique<Queen>(*this);
}

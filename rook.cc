#include "rook.h"
#include <stdlib.h>
#include <cstdlib>
#include <algorithm>

Rook::Rook(Colour colour) : Piece{colour, PieceType::Rook} {}

std::vector<LegalMove> Rook::getLegalMovesImpl(const Position &from, const Board &b) const
{
    std::vector<LegalMove> mylegalmoves;
    Position towards;

    // normal moves
    for (int i = -1; i <= 1; ++i)
    {
        for (int j = -1; j <= 1; ++j)
        {

            // check if direction is horizontal or vertical only
            if (i * j == 0 && !(i == 0 && j == 0))
            {
                int step = 1;
                int newrow = from.row + step * i;
                int newcol = from.col + step * j;

                while (0 <= newrow && newrow < 8 &&
                       0 <= newcol && newcol < 8)
                {
                    // Initialize legal move m and towards
                    towards = Position{newrow, newcol};
                    LegalMove m;

                    // check if there is nothing in the destination cell
                    if (!b.getPiece(towards))
                    {
                        m.to = towards;
                        mylegalmoves.emplace_back(m);
                    }

                    // check if there is a piece of opposite colour in the destination cell
                    else if (b.getPiece(towards)->getColour() == opposeColour(colour))
                    {
                        m.to = towards;
                        m.activity = Activity::Capture;
                        mylegalmoves.emplace_back(m);
                        break;
                    }

                    // if there is a piece of my colour in the destination cell
                    else
                    {
                        break;
                    }

                    // updates step
                    ++step;

                    // updates newrow and newcol and towards, every iteration
                    newrow = from.row + step * i;
                    newcol = from.col + step * j;
                }
            }
        }
    }

    // return
    return mylegalmoves;
}

std::unique_ptr<Piece> Rook::clone() const
{
    return std::make_unique<Rook>(*this);
}

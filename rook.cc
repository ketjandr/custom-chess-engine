#include "rook.h"
#include <stdlib.h>
#include <algorithm>

Rook::Rook(Colour colour) : Piece{colour, PieceType::Rook} {}

std::vector<LegalMove> Rook::getLegalMovesImpl(const Position &from, const Board &b)
{
    std::vector<LegalMove> mylegalmoves;
    LegalMove m;
    Position towards;

    for (int i = -1; i <= 1; ++i)
    {
        for (int j = -1; j <= 1; ++j)
        {
            if (i * j == 0)
            {
                int step = 1; // how many cells to go in that direction
                int newrow = from.row + step * i;
                char newcol = from.col + step * j;

                // loop through all possible cell destinations in that direction
                while ((0 <= newrow && newrow < 8) &&
                       ('a' <= newcol && newcol <= 'h'))
                {
                    // update the new row and new column to check
                    newrow = from.row + step * i;
                    newcol = from.col + step * j;
                    towards = Position{newrow, newcol};

                    // If there is no piece in destination
                    if (b.getPiece(towards)->getType() == PieceType::Nothing)
                    {
                        m.to = towards;
                        mylegalmoves.emplace_back(m);
                    }

                    // If there is a piece in destination and of opposite colour
                    else if (b.getPiece(towards)->getColour() == opposeColour(colour))
                    {
                        m.to = towards;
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
                }
            }
        }
    }
    return mylegalmoves;
}

bool Rook::canCastle(Position from, Position to, const Board &b) const
{
    // check if already moved
    if (movecounter > 0)
    {
        return false;
    }

    // check if king has already moved
    if (b.getPiece({0, 'e'})->getType() != PieceType::King || b.getPiece({0, 'e'})->getMoveCounter() > 0)
    {
        return false;
    }

    // check if there are pieces in between rook and king
    char small = s for ()
}

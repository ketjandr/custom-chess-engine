#include "king.h"
#include <stdlib.h>

King::King(Colour colour) : Piece{colour, PieceType::King} {}

std::vector<LegalMove> King::getLegalMovesImpl(const Position &from, const Board &b)
{
    std::vector<LegalMove> mylegalmoves;
    LegalMove m;
    Position towards;

    // handle one step moves
    for (int i = -1; i <= 1; ++i)
    {
        for (int j = -1; j <= 1; ++j)
        {
            // find newrow cell
            int newrow = from.row + i;
            char newcol = from.col + j;

            // check if cell in bounds
            if ((0 <= newrow && newrow < 8) && ('a' <= newcol && newcol <= 'h'))
            {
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
                }
            }
        }
    }

    return mylegalmoves;
}
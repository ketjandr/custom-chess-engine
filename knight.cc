#include "knight.h"
#include <cstdlib>
#include <stdlib.h>

Knight::Knight(Colour colour) : Piece{colour, PieceType::Knight} {}

std::vector<LegalMove> Knight::getLegalMovesImpl(const Position &from, const Board &b) const
{
    std::vector<LegalMove> mylegalmoves;
    Position towards;

    // loop through all possible cells for knight
    for (int i = -2; i <= 2; ++i)
    {
        for (int j = -2; j <= 2; ++j)
        {
            int newrow = from.row + i;
            int newcol = from.col + j;
            if (std::abs(i * j) == 2 &&
                0 <= newrow && newrow < 8 &&
                0 <= newcol && newcol < 8)
            {
                LegalMove m;
                towards = Position{newrow, newcol};
                if (!b.getPiece(towards))
                {
                    m.to = towards;
                    mylegalmoves.emplace_back(m);
                }
                else if (b.getPiece(towards)->getColour() == opposeColour(colour))
                {
                    m.to = towards;
                    m.activity = Activity::Capture;
                    mylegalmoves.emplace_back(m);
                }
            }
        }
    }

    // return
    return mylegalmoves;
}

std::unique_ptr<Piece> Knight::clone() const
{
    return std::make_unique<Knight>(*this);
}

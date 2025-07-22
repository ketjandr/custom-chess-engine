#include "knight.h"
#include <stdlib.h>

Knight::Knight(Colour colour) : Piece{colour, PieceType::Knight} {}

std::vector<LegalMove> Knight::getLegalMovesImpl(const Position &from, const Board &b)
{
    std::vector<LegalMove> mylegalmoves;
    LegalMove m;
    Position towards;

    // loop through all possible cells for knight
    // TO DO: check if there is a piece blocking
    for (int i = -2; i <= 2; ++i)
    {
        for (int j = -2; j <= 2; ++j)
        {
            int newrow = from.row + i;
            int newcol = from.col + j;
            if (std::abs(i * j) == 2 &&
                0 <= newrow < 8 &&
                0 <= newcol < 8)
            {
                towards = Position{newrow, newcol};
                if (b.getPiece(towards)->getType() == PieceType::Nothing)
                {
                    m.to = towards;
                    mylegalmoves.emplace_back(m);
                }
                else if (b.getPiece(towards)->getType() != PieceType::Nothing &&
                         b.getPiece(towards)->getColour() == opposeColour(colour))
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

std::unique_ptr<Piece> Knight::clone() const {
    return std::make_unique<Knight>(*this);
}

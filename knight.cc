#include "knight.h"
#include <stdlib.h>

Knight::Knight(Colour colour) : Piece{colour, PieceType::Knight} {}

std::vector<LegalMove> Knight::getLegalMovesImpl(const Position &from, const Board &b) // HAS NOT ACCOUNT FOR OUT OF BOUNDS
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
            if (std::abs(i * j) == 2)
            {
                char col = from.col + j;
                towards = Position{from.row + i, col};
                if (b.getPiece(towards)->getType() == PieceType::Nothing)
                {
                    m.to = towards;
                    mylegalmoves.emplace_back(m);
                }
            }
        }
    }
    return mylegalmoves;
}

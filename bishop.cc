#include "bishop.h"
#include <stdlib.h>

Bishop::Bishop(Colour colour) : Piece{colour, PieceType::Bishop} {}

std::vector<LegalMove> Bishop::getLegalMovesImpl(const Position &from, const Board &b)
{
    std::vector<LegalMove> mylegalmoves;
    LegalMove m;
    Position towards;

    // loop through all possible cells for Bishop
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

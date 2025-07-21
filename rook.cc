#include "rook.h"
#include <stdlib.h>

Rook::Rook(Colour colour) : Piece{colour, PieceType::Rook} {}

std::vector<LegalMove> Rook::getLegalMovesImpl(const Position &from, const Board &b)
{
    std::vector<LegalMove> mylegalmoves;
    LegalMove m;
    Position towards;
}
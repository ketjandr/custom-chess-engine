#include "piece.h"

Piece::Piece(Colour colour, PieceType type)
    : colour{colour}, type{type} {}

Colour Piece::getColour() const
{
  return colour;
}

PieceType Piece::getType() const
{
  return type;
}

std::vector<LegalMove> Piece::getLegalMoves(const Position &from, const Board &b) const
{
  // we should add more here
  return getLegalMovesImpl(from, b);
}

#include "piece.h"

Piece::Piece(Colour colour, PieceType type)
    : colour{colour}, type{type} {}

int Piece::getMoveCounter()
{
  return moveCounter;
}

Colour Piece::getColour() const
{
  return colour;
}

PieceType Piece::getType() const
{
  return type;
}

std::vector<LegalMove> Piece::getLegalMoves(const Position &from, const Board &b)
{
  // Here, add the check that each move doesn't result in the king being checked
  return getLegalMovesImpl(from, b);
}

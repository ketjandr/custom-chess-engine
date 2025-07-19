#include "piece.h"

Piece::Piece(Colour colour) : colour{colour} {}

Colour Piece::getColour() const {
  return colour;
}

std::vector<LegalMove> Piece::getLegalMoves(const Board &b) const {
    // we should add more here
  return getLegalMovesImpl(b);
}

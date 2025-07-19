#ifndef __PIECE_H__
#define __PIECE_H__

#include <vector>
#include "chessutils.h"

class Board;

class Piece {
protected:
  Colour colour;
  virtual std::vector<LegalMove> getLegalMovesImpl(const Board &b) const = 0;

public:
  Piece(Colour colour);
  virtual ~Piece() = default;

  Colour getColour() const;
  std::vector<LegalMove> getLegalMoves(const Board &b) const;
};

#endif

#ifndef __PIECE_H__
#define __PIECE_H__

#include <vector>
#include "chessutils.h"
#include "board.h" // THIS IS NEW

// class Board;

class Piece
{
protected:
  int movecounter = 0; // NEW
  Colour colour;
  PieceType type;

  virtual std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) = 0;

public:
  Piece(Colour colour, PieceType type);
  virtual ~Piece() = default;

  Colour getColour() const;
  PieceType getType() const;
  int getMoveCounter();
  std::vector<LegalMove> getLegalMoves(const Position &from, const Board &b);
};

#endif

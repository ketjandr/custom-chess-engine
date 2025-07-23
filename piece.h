#ifndef __PIECE_H__
#define __PIECE_H__

#include <vector>
#include <memory>
#include "chessutils.h"

class Board; // forward declaration

class Piece
{
protected:
  Colour colour;
  PieceType type;
  int moveCounter = 0; // NEW

  virtual std::vector<LegalMove> getLegalMovesImpl(const Position &from, const Board &b) const = 0;

public:
  Piece(Colour colour, PieceType type);
  virtual ~Piece() = default;

  Colour getColour() const;
  PieceType getType() const;
  int getMoveCounter() const;
  void incrementMoveCounter();
  std::vector<LegalMove> getLegalMoves(const Position &from, const Board &b) const;
  std::vector<LegalMove> getAllMoves(const Position &from, const Board &b) const;

  // Returns a deep copy of this Piece
  virtual std::unique_ptr<Piece> clone() const = 0;
};

#endif

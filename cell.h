#ifndef __CELL_H__
#define __CELL_H__

#include "subject.h"
#include "chessutils.h"
#include "piece.h"

class Cell : public Subject {
  Position pos;
  Piece* piece;

public:
  Cell(Position pos);

  Position getPosition() const;
  Piece* getPiece() const;
  void setPiece(Piece* p);
  void clearPiece();

  bool isEmpty() const;
};

#endif

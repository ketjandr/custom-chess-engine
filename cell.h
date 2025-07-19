#ifndef __CELL_H__
#define __CELL_H__

#include "subject.h"
#include "chessutils.h"
#include "piece.h"

class Cell : public Subject {
  int row;
  char col;
  Piece* piece;

public:
  Cell(int row, char col);

  Position getPosition() const;
  Piece* getPiece() const;
  void setPiece(Piece* p);
  void clearPiece();

  bool isEmpty() const;
};

#endif

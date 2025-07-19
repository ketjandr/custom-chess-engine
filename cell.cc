#include "cell.h"

Cell::Cell(int row, char col) : row{row}, col{col}, piece{nullptr} {}

Position Cell::getPosition() const {
  return Position{row, col};
}

Piece* Cell::getPiece() const {
  return piece;
}

void Cell::setPiece(Piece* p) {
  piece = p;
  notifyObservers(); // notify graphics/text display
}

void Cell::clearPiece() {
  piece = nullptr;
  notifyObservers();
}

bool Cell::isEmpty() const {
  return piece == nullptr;
}

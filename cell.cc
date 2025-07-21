#include "cell.h"

Cell::Cell(Position pos) : pos{pos}, piece{nullptr} {}

Position Cell::getPosition() const {
  return pos;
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

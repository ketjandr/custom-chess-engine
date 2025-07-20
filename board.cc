#include "board.h"
#include <iostream>

// === Constructor / Destructor ===
Board::Board() { /* ... */ }
Board::~Board() { /* ... */ }

// === Core Logic ===
void init() { /* ... */ };

bool Board::isCheck(Colour c) const { /* ... */ }
bool Board::isCheckmate(Colour c) const { /* ... */ }
bool Board::isStalemate(Colour c) const { /* ... */ }

void Board::applyMove(Move m) { /* ... */ }
void Board::setPiece(PieceType piece, Colour c, Position pos) { /* ... */ }
void removePiece(Position pos) { /* ... */ }
Piece* getPiece(Position pos) { /* ... */ }
bool Board::isValidSetup() const { /* ... */ }

// === Display Utilities ===
std::ostream &operator<<(std::ostream &out, const Board &b) {
    // Delegate to td->print or overload << on TextDisplay
    return out;
}

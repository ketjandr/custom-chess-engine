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
void Board::removePiece(Position pos) { /* ... */ }
Piece* Board::getPiece(Position pos) { /* ... */ }
bool Board::isValidSetup() const { /* ... */ }

void Board::resetToStandardSetup() {
    clearBoard();

    // Set major pieces for both sides
    for (int i = 0; i < 8; ++i) {
        char col = 'a' + i;

        // Pawns
        setPiece(PieceType::Pawn, Colour::White, Position{2, col});
        setPiece(PieceType::Pawn, Colour::Black, Position{7, col});
    }

    // White major pieces
    setPiece(PieceType::Rook,   Colour::White, Position{1, 'a'});
    setPiece(PieceType::Knight, Colour::White, Position{1, 'b'});
    setPiece(PieceType::Bishop, Colour::White, Position{1, 'c'});
    setPiece(PieceType::Queen,  Colour::White, Position{1, 'd'});
    setPiece(PieceType::King,   Colour::White, Position{1, 'e'});
    setPiece(PieceType::Bishop, Colour::White, Position{1, 'f'});
    setPiece(PieceType::Knight, Colour::White, Position{1, 'g'});
    setPiece(PieceType::Rook,   Colour::White, Position{1, 'h'});

    // Black major pieces
    setPiece(PieceType::Rook,   Colour::Black, Position{8, 'a'});
    setPiece(PieceType::Knight, Colour::Black, Position{8, 'b'});
    setPiece(PieceType::Bishop, Colour::Black, Position{8, 'c'});
    setPiece(PieceType::Queen,  Colour::Black, Position{8, 'd'});
    setPiece(PieceType::King,   Colour::Black, Position{8, 'e'});
    setPiece(PieceType::Bishop, Colour::Black, Position{8, 'f'});
    setPiece(PieceType::Knight, Colour::Black, Position{8, 'g'});
    setPiece(PieceType::Rook,   Colour::Black, Position{8, 'h'});
}

// === Display Utilities ===
std::ostream &operator<<(std::ostream &out, const Board &b) {
    // Delegate to td->print or overload << on TextDisplay
    return out;
}

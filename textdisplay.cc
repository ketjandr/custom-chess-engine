#include "textdisplay.h"
#include "cell.h"
#include "subject.h"
#include "chessutils.h"
#include <iostream>
#include <cctype>
#include <iomanip>

TextDisplay::TextDisplay() {
    theDisplay.resize(8, std::vector<char>(8, ' '));

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            // Light square = ' ', dark square = '-'
            theDisplay[row][col] = ((row + col) % 2 == 0) ? ' ' : '-';
        }
    }
}

TextDisplay::~TextDisplay() {
    // Nothing dynamic here, but define if needed
}

void TextDisplay::notify(Subject &whoNotified) {
    Cell &cell = dynamic_cast<Cell &>(whoNotified);
    Position pos = cell.getPosition();
    int r = pos.row;
    int c = pos.col;

    Piece *piece = cell.getPiece();

    if (!piece) {
        // Empty square, reset to original tile background
        theDisplay[r][c] = ((r + c) % 2 == 0) ? ' ' : '-';
    } else {
        PieceType type = piece->getType();
        Colour colour = piece->getColour();
        char ch = pieceTypeToChar(type);

        // Capital for white, lowercase for black
        theDisplay[r][c] = (colour == Colour::White) ? std::toupper(ch) : std::tolower(ch);
    }
}

std::ostream &operator<<(std::ostream &out, const TextDisplay &td) {
    out << "   +---+---+---+---+---+---+---+---+" << std::endl;
    for (int row = 0; row < 8; ++row) {
        out << " " << 8 - row << " |";
        for (int col = 0; col < 8; ++col) {
            out << " " << td.theDisplay[row][col] << " |";
        }
        out << std::endl;
        out << "   +---+---+---+---+---+---+---+---+" << std::endl;
    }

    out << "     a   b   c   d   e   f   g   h  " << std::endl;
    return out;
}

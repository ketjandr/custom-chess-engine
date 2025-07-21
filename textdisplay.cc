#include "textdisplay.h"
#include "cell.h"
#include "subject.h"
#include "chessutils.h"
#include <iostream>
#include <cctype>

TextDisplay::TextDisplay() {
    theDisplay.resize(8, std::vector<char>(8, ' '));

    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            // White square if (row + col) % 2 == 0, else black square
            theDisplay[row][col] = ((row + col) % 2 == 0) ? ' ' : '_';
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
        // Empty square, render with background pattern
        theDisplay[r][c] = ((r + c) % 2 == 0) ? '_' : ' ';
    } else {
        PieceType type = piece->getType();
        Colour colour = piece->getColour();

        char ch = pieceTypeToChar(type);

        // Capital for white pieces
        if (colour == Colour::White) ch = std::toupper(ch);
        else ch = std::tolower(ch);

        theDisplay[r][c] = ch;
    }
}

std::ostream &operator<<(std::ostream &out, const TextDisplay &td) {
    for (int row = 0; row < 8; ++row) {
        out << 8 - row << " ";
        for (int col = 0; col < 8; ++col) {
            out << td.theDisplay[row][col];
        }
        out << std::endl;
    }
    out << std::endl << "  abcdefgh" << std::endl;
    return out;
}

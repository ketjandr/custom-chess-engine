#include "graphicsdisplay.h"
#include "cell.h"
#include "chessutils.h"
#include <string>
#include <cctype>
#include <locale>    // For Unicode support

GraphicsDisplay::GraphicsDisplay()
    : xw(800, 800) {
    drawBoard();
}

GraphicsDisplay::~GraphicsDisplay() {
    clear();
}

void GraphicsDisplay::clear() {
    // Fill entire area with white
    xw.fillRectangle(0, 0, xw.getWidth(), xw.getHeight(), Xwindow::White);
}

// Draw a single square (background + piece)
void GraphicsDisplay::drawSquare(const Cell &cell) {
    Position pos = cell.getPosition();
    int row = pos.row;
    int col = pos.col;

    drawBackground(row, col);

    Piece *piece = cell.getPiece();
    if (piece) {
        drawPiece(row, col, piece->getType(), piece->getColour());
    }
}

// Draw entire board background
void GraphicsDisplay::drawBoard() {
    // Draw outer border rectangle (slightly larger than board)
    int borderThickness = 4;
    int boardWidth = 8 * cellSize;
    int boardHeight = 8 * cellSize;

    xw.fillRectangle(
        topLeftX - borderThickness,
        topLeftY - borderThickness,
        boardWidth + 2 * borderThickness,
        boardHeight + 2 * borderThickness,
        Xwindow::Blue
    );

    // Draw squares
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            drawBackground(row, col);
        }
    }

    // Draw file labels (a–h) along the bottom
    for (int col = 0; col < 8; ++col) {
        char fileChar = 'a' + col;
        int x = topLeftX + col * cellSize + cellSize / 2 - 5;  // center label
        int y = topLeftY + 8 * cellSize + 20;                  // below the last row
        xw.drawString(x, y, std::string(1, fileChar));
    }

    // Draw rank labels (8–1) along the left side
    for (int row = 0; row < 8; ++row) {
        char rankChar = '8' - row;
        int x = topLeftX - 20;                                 // to the left of the first column
        int y = topLeftY + row * cellSize + cellSize / 2 + 5;  // center vertically
        xw.drawString(x, y, std::string(1, rankChar));
    }
}

// Draw the checkerboard background
void GraphicsDisplay::drawBackground(int row, int col) {
    int x = topLeftX + col * cellSize;
    int y = topLeftY + row * cellSize;

    // Wooden-style colors
    const int lightWood = 0xDEB887; // Light brown (Burlywood)
    const int darkWood = 0x8B4513;  // SaddleBrown

    int color = ((row + col) % 2 == 0) ? lightWood : darkWood;
    xw.fillRectangle(x, y, cellSize, cellSize, color);
}

void GraphicsDisplay::drawPiece(int row, int col, PieceType pieceType, Colour colour) {
    int x = topLeftX + col * cellSize + cellSize / 2 - 12; // Adjusted center
    int y = topLeftY + row * cellSize + cellSize / 2 + 12; // Adjusted center

    std::string symbol;

    if (colour == Colour::White) {
        if (pieceType == PieceType::King)      symbol = "K";
        else if (pieceType == PieceType::Queen)  symbol = "Q";
        else if (pieceType == PieceType::Rook)   symbol = "R";
        else if (pieceType == PieceType::Bishop) symbol = "B";
        else if (pieceType == PieceType::Knight) symbol = "N";
        else if (pieceType == PieceType::Pawn)   symbol = "P";
    } else {
        if (pieceType == PieceType::King)      symbol = "k";
        else if (pieceType == PieceType::Queen)  symbol = "q";
        else if (pieceType == PieceType::Rook)   symbol = "r";
        else if (pieceType == PieceType::Bishop) symbol = "b";
        else if (pieceType == PieceType::Knight) symbol = "n";
        else if (pieceType == PieceType::Pawn)   symbol = "p";
    }

    // Set color before drawing
    if (colour == Colour::White) {
        xw.setColour(Xwindow::White);  // white text
    } else {
        xw.setColour(Xwindow::Black);  // black text
    }

    if (!symbol.empty()) {
        xw.drawBigString(x, y, symbol); // uses larger font
    }

    // Reset to default color (optional)
    xw.setColour(Xwindow::Black);
}

// Called when a Cell changes (Observer pattern)
void GraphicsDisplay::notify(Subject &whoNotified) {
    Cell &cell = dynamic_cast<Cell &>(whoNotified);
    drawSquare(cell);
}

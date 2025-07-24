#include "graphicsdisplay.h"
#include "cell.h"
#include "chessutils.h"
#include <string>
#include <cctype>
#include <locale>    // For Unicode support

GraphicsDisplay::GraphicsDisplay()
    : xw(500, 500) {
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
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 8; ++col) {
            drawBackground(row, col);
        }
    }
}

// Draw the checkerboard background
void GraphicsDisplay::drawBackground(int row, int col) {
    int x = topLeftX + col * cellSize;
    int y = topLeftY + row * cellSize;
    int color = ((row + col) % 2 == 0) ? Xwindow::White : Xwindow::Black;
    xw.fillRectangle(x, y, cellSize, cellSize, color);
}

void GraphicsDisplay::drawPiece(int row, int col, PieceType pieceType, Colour colour) {
    int x = topLeftX + col * cellSize + 15;  // Adjust for centering horizontally
    int y = topLeftY + row * cellSize + 35;  // Adjust for centering vertically

    std::string symbol;

    if (colour == Colour::White) {
        if (pieceType == PieceType::King)      symbol = "♔";
        else if (pieceType == PieceType::Queen)  symbol = "♕";
        else if (pieceType == PieceType::Rook)   symbol = "♖";
        else if (pieceType == PieceType::Bishop) symbol = "♗";
        else if (pieceType == PieceType::Knight) symbol = "♘";
        else if (pieceType == PieceType::Pawn)   symbol = "♙";
    } else {
        if (pieceType == PieceType::King)      symbol = "♚";
        else if (pieceType == PieceType::Queen)  symbol = "♛";
        else if (pieceType == PieceType::Rook)   symbol = "♜";
        else if (pieceType == PieceType::Bishop) symbol = "♝";
        else if (pieceType == PieceType::Knight) symbol = "♞";
        else if (pieceType == PieceType::Pawn)   symbol = "♟";

    }

    if (!symbol.empty()) {
        xw.drawString(x, y, symbol);
    }
}

// Called when a Cell changes (Observer pattern)
void GraphicsDisplay::notify(Subject &whoNotified) {
    Cell &cell = dynamic_cast<Cell &>(whoNotified);
    drawSquare(cell);
}

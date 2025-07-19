#include "graphicsdisplay.h"
#include "subject.h"
#include "cell.h"
#include <cctype>

GraphicsDisplay::GraphicsDisplay() {
    xw = new Xwindow;
}

GraphicsDisplay::~GraphicsDisplay() {
    delete xw;
}

void GraphicsDisplay::notify(Subject &whoNotified) {
    // Will be implemented to update piece on the board based on Cell
}

void GraphicsDisplay::drawSquare(int row, char col, char pieceType) {
    // Convert (row, col) to pixel positions
    // Alternate square color based on (row + col) % 2
    // Draw background square, then draw piece text
}

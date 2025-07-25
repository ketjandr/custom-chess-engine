#ifndef GRAPHICSDISPLAY_H
#define GRAPHICSDISPLAY_H

#include "observer.h"
#include "window.h"
#include "piece.h"
#include "cell.h"

class GraphicsDisplay : public Observer {
    Xwindow xw;
    const int cellSize = 90;
    const int topLeftX = 40;
    const int topLeftY = 40;

    void drawPiece(int row, int col, PieceType pieceType, Colour colour);
    void drawBackground(int row, int col);

public:
    GraphicsDisplay();                     // Constructor
    ~GraphicsDisplay();                    // Destructor

    void notify(Subject &whoNotified) override;                // Observer update
    void drawSquare(const Cell &cell); // Draw square and piece
    void drawBoard();                                          // Draw full board
    void clear();                                              // Clear display
};

#endif

#ifndef GRAPHICSDISPLAY_H
#define GRAPHICSDISPLAY_H

#include "observer.h"
#include "window.h"

class GraphicsDisplay : public Observer {
    Xwindow *xw;
    const int cellSize = 50;
    const int topLeftX = 50;
    const int topLeftY = 50;

public:
    GraphicsDisplay();                     // Constructor
    ~GraphicsDisplay();                    // Destructor

    void notify(Subject &whoNotified) override; // Observer update
    void drawSquare(int row, char col, char pieceType); // Utility to draw square/piece
};

#endif

#ifndef WINDOW_H
#define WINDOW_H

#include <X11/Xlib.h>
#include <string>

class Xwindow {
    Display *d;
    Window w;
    int s, width, height;
    GC gc;
    unsigned long colours[5]; // Indexed color mapping

public:
    // Constructor: opens a window of given dimensions
    Xwindow(int width = 500, int height = 500);

    // Destructor: closes the window
    ~Xwindow();

    // Colors supported
    enum { White = 0, Black, Red, Green, Blue };

    // Accessors
    int getWidth() const;
    int getHeight() const;

    // Draw a filled rectangle with color
    void fillRectangle(int x, int y, int width, int height, int colour = Black);

    // Draw text string at given location
    void drawString(int x, int y, std::string msg);
};

#endif

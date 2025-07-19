#ifndef TEXTDISPLAY_H
#define TEXTDISPLAY_H

#include "observer.h"
#include <vector>
#include <string>

class Cell;

class TextDisplay : public Observer {
    std::vector<std::vector<char>> theDisplay;  // 8x8 grid of display chars

public:
    TextDisplay();                              // Constructor
    ~TextDisplay();                             // Destructor

    void notify(Subject &whoNotified) override; // Observer update
    friend std::ostream &operator<<(std::ostream &out, const TextDisplay &td);
};

#endif

#include "textdisplay.h"
#include "cell.h"
#include "subject.h"
#include <iostream>

TextDisplay::TextDisplay() {
    // Initialize empty board display
}

TextDisplay::~TextDisplay() {
    // Nothing dynamic here, but define if needed
}

void TextDisplay::notify(Subject &whoNotified) {
    // Will update theDisplay[row][col] based on Cell's state
}

std::ostream &operator<<(std::ostream &out, const TextDisplay &td) {
    // Will print the 8x8 board to terminal
    return out;
}

#include "humanplayer.h"
#include <iostream>
#include <string>

using namespace std;

HumanPlayer::HumanPlayer(Colour colour) : Player{colour} {}

Move HumanPlayer::getMove(const Board &b) {
    string fromStr, toStr, promoStr;
    cin >> fromStr >> toStr;

    Position from{8 - (fromStr[1] - '0'), fromStr[0] - 'a'};
    Position to{8 - (toStr[1] - '0'), toStr[0] - 'a'};
    PieceType promoteTo = PieceType::Queen;

    if (cin.peek() != '\n') {
        cin >> promoStr;
        if (!promoStr.empty()) {
            char c = tolower(promoStr[0]);
            if (c == 'q') promoteTo = PieceType::Queen;
            else if (c == 'r') promoteTo = PieceType::Rook;
            else if (c == 'b') promoteTo = PieceType::Bishop;
            else if (c == 'n') promoteTo = PieceType::Knight;
        }
    }

    return Move{from, to, promoteTo};
}

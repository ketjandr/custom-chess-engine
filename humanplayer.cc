#include "humanplayer.h"
#include <iostream>
#include <string>

using namespace std;

HumanPlayer::HumanPlayer(Colour colour) : Player{colour} {}

Move HumanPlayer::getMove(const Board &b) {
    string fromStr, toStr, promoStr;
    cin >> fromStr >> toStr;

    Position from{fromStr[1] - '0', fromStr[0]};
    Position to{toStr[1] - '0', toStr[0]};
    PieceType promoteTo = PieceType::Nothing;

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

#include "humanplayer.h"
#include <iostream>
#include <string>

using namespace std;

HumanPlayer::HumanPlayer(Colour colour) : Player{colour} {}

Move HumanPlayer::getMove(const Board &b) {
    string fromStr, toStr;
    char promoteChar = '\0';

    cin >> fromStr >> toStr;
    Position from{fromStr[0] - 'a', fromStr[1] - '1'};
    Position to{toStr[0] - 'a', toStr[1] - '1'};

    PieceType promoteTo = PieceType::Nothing;
    if (cin.peek() != '\n') {
        cin >> promoteChar;
        switch (promoteChar) {
            case 'q': promoteTo = PieceType::Queen; break;
            case 'r': promoteTo = PieceType::Rook; break;
            case 'b': promoteTo = PieceType::Bishop; break;
            case 'n': promoteTo = PieceType::Knight; break;
        }
    }

    return Move{from, to, promoteTo};
}

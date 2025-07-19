#include <iostream>
#include <string>
#include <memory>
#include "board.h"
#include "chessutils.h"

using namespace std;

int main() {
    string cmd;
    Board board;
    Colour whoseMove = Colour::White;  // White starts in chess

    shared_ptr<Player> whitePlayer;
    shared_ptr<Player> blackPlayer;

    while (cin >> cmd) {
        if (cin.fail()) break;

        if (cmd == "game") {
            string p1Type, p2Type;
            cin >> p1Type >> p2Type;

            // Initialize board to default layout
            board.init(); // sets up the initial chess board
            whoseMove = Colour::White;

            // Create players
            if (p1Type == "human") whitePlayer = make_shared<HumanPlayer>(Colour::White);
            else whitePlayer = make_shared<ComputerPlayer>(Colour::White, stoi(p1Type.substr(5))); // e.g. "computer1"

            if (p2Type == "human") blackPlayer = make_shared<HumanPlayer>(Colour::Black);
            else blackPlayer = make_shared<ComputerPlayer>(Colour::Black, stoi(p2Type.substr(5)));

            cout << board;
        }

        else if (cmd == "move") {
            string from, to, promo;
            cin >> from >> to;
            bool promotion = false;

            if (cin.peek() != '\n' && cin >> promo) {
                promotion = true;
            }

            // Get current player
            shared_ptr<Player> currentPlayer = whoseMove == Colour::White ? whitePlayer : blackPlayer;

            // Create move and apply via Board
            // If illegal, print message and continue
            // If move ends game, declare winner

            // Switch turn
            whoseMove = whoseMove == Colour::White ? Colour::Black : Colour::White;
        }

        else if (cmd == "resign") {
            cout << (whoseMove == Colour::White ? "Black" : "White") << " wins!" << endl;
            // Reset or break loop
        }

        else if (cmd == "setup") {
            // Enter setup mode, allow adding/removing pieces
            // Must validate king presence and positioning
            // Use board.setPiece(...) and board.clearBoard()
        }

        else {
            cerr << "Invalid command." << endl;
        }
    }

    return 0;
}

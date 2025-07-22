#include <iostream>
#include <string>
#include <memory>
#include "board.h"
#include "chessutils.h"
#include "humanplayer.h"
#include "compplayer.h"

using namespace std;

int main() {
    string cmd;
    Board board;
    Colour whoseMove = Colour::White;  // White starts in chess
    bool hasGameStarted = false;

    shared_ptr<Player> whitePlayer;
    shared_ptr<Player> blackPlayer;

    board.resetToStandardSetup();

    while (cin >> cmd) {
        if (cin.fail()) break;

        if (cmd == "game") {
            if (hasGameStarted) {
                cerr << "Game already in progress. Please resign before starting a new game." << endl;
                continue;
            }
            hasGameStarted = true;

            string p1Type, p2Type;
            cin >> p1Type >> p2Type;

            // Initialize board to default layout
            whoseMove = Colour::White;

            // Create players
            if (p1Type == "human") whitePlayer = make_shared<HumanPlayer>(Colour::White);
            else if (p1Type.length() > 8) {
                try {
                    int level = stoi(p1Type.substr(8));
                    if (level == 1) whitePlayer = make_shared<Level1>(Colour::White);
                    if (level == 2) whitePlayer = make_shared<Level2>(Colour::White);
                    if (level == 3) whitePlayer = make_shared<Level3>(Colour::White);
                    // TODO: add more levels
                } catch (const exception &e) {
                    cerr << "Invalid computer level: " << p1Type << endl;
                }
            }

            if (p2Type == "human") blackPlayer = make_shared<HumanPlayer>(Colour::Black);
            else if (p2Type.length() > 8) {
                try {
                    int level = stoi(p2Type.substr(8));
                    if (level == 1) blackPlayer = make_shared<Level1>(Colour::Black);
                    if (level == 2) blackPlayer = make_shared<Level2>(Colour::Black);
                    if (level == 3) blackPlayer = make_shared<Level3>(Colour::Black);
                    // TODO: add more levels
                } catch (const exception &e) {
                    cerr << "Invalid computer level: " << p2Type << endl;
                }
            }

            cout << board;
        }

        else if (cmd == "move" && hasGameStarted) {
            // Get current player
            shared_ptr<Player> currentPlayer = whoseMove == Colour::White ? whitePlayer : blackPlayer;

            // Get their move
            Move m = currentPlayer->getMove(board);

            // Apply the move, and check if it's legal
            bool movedLegally = board.applyMove(m);

            if (movedLegally) {
                whoseMove = whoseMove == Colour::White ? Colour::Black : Colour::White; // Switch turns
                cout << board;
                if (board.isCheckmate(whoseMove)) {
                    cout << "Checkmate! " 
                        << (whoseMove == Colour::White ? "Black" : "White") 
                        << " wins!" << endl;
                    hasGameStarted = false;
                }
                else if (board.isStalemate(whoseMove)) {
                    cout << "Stalemate!" << endl;
                    hasGameStarted = false;
                }
                else if (board.isCheck(whoseMove)) {
                    cout << (whoseMove == Colour::White ? "White" : "Black") 
                        << " is in check." << endl;
                }
            } else {
                cerr << "Invalid move: this move is illegal!" << endl;
            }
        }

        else if (cmd == "resign" && hasGameStarted) {
            cout << (whoseMove == Colour::White ? "Black" : "White") << " wins!" << endl;
            hasGameStarted = false;
        }

        else if (cmd == "setup" && !hasGameStarted) {
                string subCmd;

                while (cin >> subCmd) {
                    if (subCmd == "done") {
                        if (!board.isValidSetup()) {
                            cerr << "Invalid board setup: must have 1 white king, 1 black king, no pawns on first/last row, and no check." << endl;
                            continue;
                        }
                        break;
                    } else if (subCmd == "+") {
                        char pieceChar;
                        string posStr;
                        cin >> pieceChar >> posStr;

                        Colour c = isupper(pieceChar) ? Colour::White : Colour::Black;
                        PieceType pt = charToPieceType(pieceChar);

                        if (posStr.size() != 2 || posStr[0] < 'a' || posStr[0] > 'h' ||
                            posStr[1] < '1' || posStr[1] > '8') {
                            cerr << "Invalid position format: " << posStr << endl;
                            continue;
                        }

                        int row = 8 - (posStr[1] - '0');
                        int col = posStr[0] - 'a';
                        Position pos{row, col};

                        board.createPiece(pt, c, pos);
                        cout << board;
                    } else if (subCmd == "-") {
                        string posStr;
                        cin >> posStr;

                        if (posStr.size() != 2 || posStr[0] < 'a' || posStr[0] > 'h' ||
                            posStr[1] < '1' || posStr[1] > '8') {
                            cerr << "Invalid position format: " << posStr << endl;
                            continue;
                        }

                        int row = 8 - (posStr[1] - '0');
                        int col = posStr[0] - 'a';
                        Position pos{row, col};

                        board.removePiece(pos);
                        cout << board;
                    } else if (subCmd == "=") {
                        string colourStr;
                        cin >> colourStr;
                        whoseMove = (colourStr == "white") ? Colour::White : Colour::Black;
                    } else if (subCmd == "standard") {
                        board.resetToStandardSetup();
                        cout << board;
                    } else if (subCmd == "clear") {
                        board.clearBoard();
                        cout << board;
                    } else {
                        cerr << "Unknown setup command: " << subCmd << endl;
                    }
                }
        }

        else {
            cerr << "Invalid command: " << cmd << endl;
        }
    }

    return 0;
}

#include <iostream>
#include <string>
#include <memory>
#include "board.h"
#include "chessutils.h"
#include "humanplayer.h"
#include "compplayer.h"
#include "level1.h"
#include "level2.h"
#include "level3.h"

using namespace std;

int main()
{
    std::cout << "Welcome to Chess!" << std::endl;
    std::cout << "Initializing board... Please wait." << std::endl;

    string cmd;

    Board board;
    board.enableTextDisplay();
    board.enableGraphics(); // comment to compile without graphics

    Board savedSetup;
    Colour whoStarts = Colour::White; // default: White starts in chess
    Colour whoseMove = whoStarts;
    bool hasGameStarted = false;

    // Players
    shared_ptr<Player> whitePlayer;
    shared_ptr<Player> blackPlayer;

    // Scores
    double whiteScore = 0;
    double blackScore = 0;

    board.resetToStandardSetup(); // Start with a standard chess setup
    savedSetup = board;

    std::cout << "Done!" << std::endl;

    while (cin >> cmd)
    {
        if (cin.fail())
            break;

        if (cmd == "game")
        {
            if (hasGameStarted)
            {
                cerr << "Game already in progress. Please resign before starting a new game." << endl;
                continue;
            }
            hasGameStarted = true;
            std::cout << "Initializing game... Please wait.\n";

            string p1Type, p2Type;
            cin >> p1Type >> p2Type;

            // Initialize board to default layout
            whoseMove = whoStarts;

            // Create players
            if (p1Type == "human")
                whitePlayer = make_shared<HumanPlayer>(Colour::White);
            else if (p1Type.length() > 8)
            {
                try
                {
                    int level = stoi(p1Type.substr(8));
                    if (level == 1)
                        whitePlayer = make_shared<Level1>(Colour::White, board);
                    if (level == 2)
                        whitePlayer = make_shared<Level2>(Colour::White, board);
                    if (level == 3)
                        whitePlayer = make_shared<Level3>(Colour::White, board);
                    // TODO: add more levels
                }
                catch (const exception &e)
                {
                    cerr << "Invalid computer level: " << p1Type << endl;
                }
            }

            if (p2Type == "human")
                blackPlayer = make_shared<HumanPlayer>(Colour::Black);
            else if (p2Type.length() > 8)
            {
                try
                {
                    int level = stoi(p2Type.substr(8));
                    if (level == 1)
                        blackPlayer = make_shared<Level1>(Colour::Black, board);
                    if (level == 2)
                        blackPlayer = make_shared<Level2>(Colour::Black, board);
                    if (level == 3)
                        blackPlayer = make_shared<Level3>(Colour::Black, board);
                    // TODO: add more levels
                }
                catch (const exception &e)
                {
                    cerr << "Invalid computer level: " << p2Type << endl;
                }
            }

            board = savedSetup;
            cout << board;
            cout << (whoseMove == Colour::White ? "White" : "Black") << "'s turn." << endl;
        }

        else if (cmd == "move" && hasGameStarted)
        {
            // Get current player
            shared_ptr<Player> currentPlayer = whoseMove == Colour::White ? whitePlayer : blackPlayer;

            // Get their move
            Move m = currentPlayer->getMove(board);

            // Apply the move, and check if it's legal
            bool movedLegally = board.applyMove(m, whoseMove);

            if (movedLegally)
            {
                whoseMove = whoseMove == Colour::White ? Colour::Black : Colour::White; // Switch turns
                cout << board;
                // Checkmate
                if (board.isCheckmate(whoseMove))
                {
                    cout << "Checkmate! "
                         << (whoseMove == Colour::White ? "Black" : "White") << " wins!" << endl;
                    if (whoseMove == Colour::White)
                        blackScore += 1;
                    else
                        whiteScore += 1;
                    hasGameStarted = false;
                }
                // Stalemate
                else if (board.isStalemate(whoseMove))
                {
                    cout << "Stalemate!" << endl;
                    whiteScore += 0.5;
                    blackScore += 0.5;
                    hasGameStarted = false;
                }
                // Check
                else if (board.isCheck(whoseMove))
                {
                    cout << (whoseMove == Colour::White ? "White" : "Black")
                         << " is in check." << endl;
                }
            }
            else
            {
                cerr << "Invalid move: this move is illegal!" << endl;
            }

            if (hasGameStarted)
                cout << (whoseMove == Colour::White ? "White" : "Black") << "'s turn." << endl;
        }

        else if (cmd == "resign" && hasGameStarted)
        {
            cout << (whoseMove == Colour::White ? "Black" : "White") << " wins!" << endl;
            if (whoseMove == Colour::White)
                blackScore += 1;
            else
                whiteScore += 1;
            hasGameStarted = false;
        }

        else if (cmd == "setup" && !hasGameStarted)
        {
            string subCmd;

            while (cin >> subCmd)
            {
                if (subCmd == "done")
                {
                    if (!board.isValidSetup())
                    {
                        cerr << "Invalid board setup: must have 1 white king, 1 black king, no pawns on first/last row, and no check." << endl;
                        continue;
                    }
                    savedSetup = board;
                    break;
                }
                else if (subCmd == "+")
                {
                    char pieceChar;
                    string posStr;
                    cin >> pieceChar >> posStr;

                    Colour c = isupper(pieceChar) ? Colour::White : Colour::Black;
                    PieceType pt = charToPieceType(pieceChar);

                    if (posStr.size() != 2 || posStr[0] < 'a' || posStr[0] > 'h' ||
                        posStr[1] < '1' || posStr[1] > '8')
                    {
                        cerr << "Invalid position format: " << posStr << endl;
                        continue;
                    }

                    int row = 8 - (posStr[1] - '0');
                    int col = posStr[0] - 'a';
                    Position pos{row, col};

                    board.removePiece(pos);
                    board.createPiece(pt, c, pos);
                    cout << board;
                }
                else if (subCmd == "-")
                {
                    string posStr;
                    cin >> posStr;

                    if (posStr.size() != 2 || posStr[0] < 'a' || posStr[0] > 'h' ||
                        posStr[1] < '1' || posStr[1] > '8')
                    {
                        cerr << "Invalid position format: " << posStr << endl;
                        continue;
                    }

                    int row = 8 - (posStr[1] - '0');
                    int col = posStr[0] - 'a';
                    Position pos{row, col};

                    board.removePiece(pos);
                    cout << board;
                }
                else if (subCmd == "=")
                {
                    string colourStr;
                    cin >> colourStr;
                    whoStarts = (colourStr == "white") ? Colour::White : Colour::Black;
                }
                else if (subCmd == "standard")
                {
                    board.resetToStandardSetup();
                    cout << board;
                }
                else if (subCmd == "clear")
                {
                    board.clearBoard();
                    cout << board;
                }
                else
                {
                    cerr << "Unknown setup command: " << subCmd << endl;
                }
            }
        }

        else if (cmd == "help")
        {
            cout << "Available commands:\n"
                 << "  game [whitePlayer] [blackPlayer]       - Start a new game with two players\n"
                 << "     > player types: human, computer[1-3] (e.g., computer1)\n"
                 << "  move [from] [to]                       - Move a piece (e.g., move e2 e4)\n"
                 << "     > Promotion: add piece letter (e.g., move e7 e8 q)\n"
                 << "  resign                                 - Resign the current game\n"
                 << "  setup                                  - Enter setup mode before the game starts\n"
                 << "     > + [piece] [pos]        e.g., + K e1\n"
                 << "     > - [pos]                e.g., - e1\n"
                 << "     > = [white|black]        Set who plays first\n"
                 << "     > standard               Load standard starting position\n"
                 << "     > clear                  Clear the entire board\n"
                 << "     > done                   Finish setup\n"
                 << "  help                                   - Display this help menu\n"
                 << endl;
        }

        else
        {
            cerr << "Invalid command: " << cmd << endl;
        }
    }

    cout << "Final Score:\n"
         << "White: " << whiteScore << "\n"
         << "Black: " << blackScore << endl;

    return 0;
}

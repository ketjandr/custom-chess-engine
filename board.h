#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <memory>
#include "cell.h"
#include "piece.h"
#include "chessutils.h"
#include "textdisplay.h"
#include "graphicsdisplay.h"

class Board
{
    // === Fields ===
    Cell *kingWhite;
    Cell *kingBlack;
    std::vector<std::vector<Cell>> cells;
    std::unique_ptr<TextDisplay> td;
    std::unique_ptr<GraphicsDisplay> gd;
    std::vector<std::unique_ptr<Piece>> activePieces;
    std::vector<Piece *> capturedWhitePieces;
    std::vector<Piece *> capturedBlackPieces;
    int moveCounter;

public:
    // === Constructor / Destructor ===
    Board();
    ~Board();
    Board(const Board &other);
    Board &operator=(const Board &other);

    // Getters/Setters
    int getMoveCounter() const;
    void setMoveCounter(int mc);

    // === Core Logic ===
    bool isCheck(Colour c) const;
    bool isCheckmate(Colour c) const;
    bool isStalemate(Colour c) const;

    bool applyMove(Move m, Colour whoseMove);
    void createPiece(PieceType pieceType, Colour c, Position pos); // add new piece
    void setPiece(Piece *piece, Position pos);                     // set an existing Piece to a Cell
    void movePiece(Position from, Position to);
    Piece *removePiece(Position pos);
    Piece *getPiece(Position pos) const;
    void clearBoard();
    bool isValidSetup() const;
    void resetToStandardSetup();
    std::vector<Piece *> getActivePieces(Colour c) const; // NEW

    // === Display Utilities ===
    friend std::ostream &operator<<(std::ostream &out, const Board &b);
    void enableTextDisplay();
    void enableGraphics();
};

#endif

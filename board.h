#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include <memory>
#include "cell.h"
#include "chessutils.h"
#include "textdisplay.h"
#include "graphicsdisplay.h"

class Board
{
    // === Fields ===
    Cell *kingWhite;
    Cell *kingBlack;
    Colour turn;
    std::vector<std::vector<Cell>> cells;
    std::unique_ptr<TextDisplay> td;
    std::unique_ptr<GraphicsDisplay> gd;

public:
    // === Constructor / Destructor ===
    Board();
    ~Board();

    // === Core Logic ===
    void init();

    bool isCheck(Colour c) const;
    bool isCheckmate(Colour c) const;
    bool isStalemate(Colour c) const;

    void applyMove(Move m);
    void setPiece(PieceType piece, Colour c, Position pos);  // add new piece
    void setPiece(Piece *piece, Position from, Position to); // move piece from one cell to another
    void removePiece(Position pos);
    Piece *getPiece(Position pos) const;
    bool isValidSetup() const;
    void resetToStandardSetup();
    void clearBoard();

    // === Display Utilities ===
    friend std::ostream &operator<<(std::ostream &out, const Board &b);
};

#endif

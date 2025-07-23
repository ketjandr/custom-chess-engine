#include "king.h"
#include <stdlib.h>
#include <algorithm>

King::King(Colour colour) : Piece{colour, PieceType::King} {}

std::vector<LegalMove> King::getLegalMovesImpl(const Position &from, const Board &b) const
{
    std::vector<LegalMove> mylegalmoves;
    Position towards;

    // handle one step moves
    for (int i = -1; i <= 1; ++i)
    {
        for (int j = -1; j <= 1; ++j)
        {
            // find newrow cell
            int newrow = from.row + i;
            int newcol = from.col + j;

            // check if cell in bounds
            if ((0 <= newrow && newrow < 8) && (0 <= newcol && newcol < 8) && !(i == 0 && j == 0))
            {
                // initialize legal move m and towards
                LegalMove m;
                towards = Position{newrow, newcol};

                // If there is no piece in destination
                if (!b.getPiece(towards))
                {
                    m.to = towards;
                    mylegalmoves.emplace_back(m);
                }

                // If there is a piece in destination and of opposite colour
                else if (b.getPiece(towards)->getColour() == opposeColour(colour))
                {
                    m.to = towards;
                    m.activity = Activity::Capture;
                    mylegalmoves.emplace_back(m);
                }
            }
        }
    }

    // handle castling moves
    // (when rook is in left)
    LegalMove m;
    towards = Position{from.row, 2};
    if (canCastle(from, towards, b))
    {
        m.to = towards;
        m.activity = Activity::Castling;
        mylegalmoves.emplace_back(m);
    }

    // (when rook is in right)
    towards = Position{from.row, 6};
    if (canCastle(from, towards, b))
    {
        m.to = towards;
        m.activity = Activity::Castling;
        mylegalmoves.emplace_back(m);
    }

    // return
    return mylegalmoves;
}

bool King::canCastle(Position from, Position to, const Board &b) const
{
    // Note: from has to accurately present the current position of king
    // make sure from are valid starting positions for the king
    if ((from.row != 0 && from.row != 7) || from.col != 4)
    {
        return false;
    }

    // make sure to are valid ending positions for king
    if (to.row != from.row || (to.col != 2 && to.col != 6))
    {
        return false;
    }

    // make sure king is in the right spot, and has not moved
    if (moveCounter > 0)
    {
        return false;
    }

    // check which way the king wants to castle
    int rook_col;
    if (to.col == 2)
    {
        rook_col = 0;
    }
    else if (to.col == 6)
    {
        rook_col = 7;
    }
    else
    {
        return false;
    }

    // check if rook has not moved
    if (!b.getPiece({from.row, rook_col}) ||
        b.getPiece({from.row, rook_col})->getType() != PieceType::Rook ||
        b.getPiece({from.row, rook_col})->getMoveCounter() > 0)
    {
        return false;
    }

    // check if there are pieces between rook and king
    int small = std::min(rook_col, 4);
    int large = std::max(rook_col, 4);
    for (int i = small + 1; i < large; ++i)
    {
        if (b.getPiece({from.row, i}))
        {
            return false;
        }
    }

    // Check if king is being checked in all positions up to its final
    Board tempboard = b;
    small = std::min(to.col, 4);
    large = std::max(to.col, 4);
    for (int i = small; i <= large; ++i)
    {
        tempboard.movePiece({from.row, 4}, {from.row, i});
        if (tempboard.isCheck(colour)) // move piece doesn't depend on the movecounter of any of the pieces
        {
            tempboard.movePiece({from.row, i}, {from.row, 4});
            return false;
        }
        tempboard.movePiece({from.row, i}, {from.row, 4});
    }

    // If all is true
    return true;
}

std::unique_ptr<Piece> King::clone() const
{
    return std::make_unique<King>(*this);
}

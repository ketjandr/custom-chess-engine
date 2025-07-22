#include "rook.h"
#include <stdlib.h>
#include <algorithm>

Rook::Rook(Colour colour) : Piece{colour, PieceType::Rook} {}

std::vector<LegalMove> Rook::getLegalMovesImpl(const Position &from, const Board &b)
{
    std::vector<LegalMove> mylegalmoves;
    LegalMove m;
    Position towards;

    // normal moves
    for (int i = -1; i <= 1; ++i)
    {
        for (int j = -1; j <= 1; ++j)
        {

            // check if direction is horizontal or vertical only
            if (i * j == 0)
            {
                int step = 1;
                int newrow = from.row + step * i;
                int newcol = from.col + step * j;

                while (0 <= newrow < 8 && 0 <= newcol < 8)
                {
                    // updates newrow and newcol and towards, every iteration
                    newrow = from.row + step * i;
                    newcol = from.col + step * j;
                    towards = Position{newrow, newcol};

                    // check if canCastle
                    if (canCastle(from, towards, b))
                    {
                        m.to = towards;
                        m.activity = Activity::Castling;
                        mylegalmoves.emplace_back(m);
                    }

                    // if cannot Castle
                    else
                    {
                        // check if there is nothing in the destination cell
                        if (b.getPiece(towards)->getType() == PieceType::Nothing)
                        {
                            m.to = towards;
                            mylegalmoves.emplace_back(m);
                        }

                        // check if there is a piece of opposite colour in the destination cell
                        else if (b.getPiece(towards)->getType() != PieceType::Nothing &&
                                 b.getPiece(towards)->getColour() == opposeColour(colour))
                        {
                            m.to = towards;
                            m.activity = Activity::Capture;
                            mylegalmoves.emplace_back(m);
                            break;
                        }

                        // if there is a piece of my colour in the destination cell
                        else
                        {
                            break;
                        }
                    }

                    // updates step
                    ++step;
                }
            }
        }
    }

    // return
    return mylegalmoves;
}

bool Rook::canCastle(Position from, Position to, const Board &b) const
{
    // Note: from has to accurately present the current position of rook
    // make sure from are valid starting positions for the rook
    if ((from.row != 0 && from.row != 7) || (from.col != 0 && from.col != 7))
    {
        return false;
    }

    // make sure to are valid ending positions
    if ((from.col == 0 && to.col != 3) || (from.col == 7 && to.col != 5))
    {
        return false;
    }

    // make sure Rook has not moved
    if (moveCounter > 0)
    {
        return false;
    }

    // make sure king is in the right spot, and has not moved
    if (b.getPiece({from.row, 4})->getType() != PieceType::King ||
        b.getPiece({from.row, 4})->getMoveCounter() > 0)
    {
        return false;
    }

    // make sure no pieces between rook and king
    int small = std::min(from.col, 4);
    int large = std::max(from.col, 4);
    for (int i = small + 1; i < large; ++i)
    {
        if (b.getPiece({from.row, i})->getType() != PieceType::Nothing)
        {
            return false;
        }
    }

    // determine small index and large index based on the rook position
    if (from.col == 0)
    {
        small = 2;
        large = 4;
    }
    else
    {
        small = 4;
        large = 6;
    }

    // make sure king is not being checked in all positions from start to end
    Board tempboard = b;
    for (int i = small; i <= large; ++i)
    {
        tempboard.movePiece({from.row, 4}, {from.row, i});
        if (tempboard.isCheck(colour))
        {
            tempboard.movePiece({from.row, i}, {from.row, 4});
            return false;
        }
        tempboard.movePiece({from.row, i}, {from.row, 4});
    }

    // If all conditions met
    return true;
}

std::unique_ptr<Piece> Rook::clone() const {
    return std::make_unique<Rook>(*this);
}

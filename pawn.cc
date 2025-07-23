#include "pawn.h"
#include <cstdlib>
#include <stdlib.h>

Pawn::Pawn(Colour colour) : Piece{colour, PieceType::Pawn} {}

int Pawn::getTwoStep_MoveCounter() const
{
    return TwoStep_MoveCounter;
}

void Pawn::setTwoStep_MoveCounter(int movecounter)
{
    TwoStep_MoveCounter = movecounter;
}

std::vector<LegalMove> Pawn::getLegalMovesImpl(const Position &from, const Board &b) const
{
    std::vector<LegalMove> mylegalmoves;
    Position towards;

    // -- if colour is black --
    if (b.getPiece(from)->getColour() == Colour::Black)
    {
        // check if pawn is at the edge
        if (from.row == 7)
        {
            return mylegalmoves;
        }

        // move one step forward
        towards = Position{from.row + 1, from.col};
        if (!b.getPiece(towards))
        {
            LegalMove m;
            m.to = towards;
            // check if pawn is going towards the edge
            if (canPromote(towards))
            {
                m.activity = Activity::Promotion;
            }
            mylegalmoves.emplace_back(m);
        }

        // move two steps forward
        if (from.row + 2 < 8)
        {
            towards = Position{from.row + 2, from.col};
            if (moveCounter == 0 &&
                !b.getPiece({from.row + 1, from.col}) &&
                !b.getPiece(towards))
            {
                LegalMove m;
                m.to = towards;
                mylegalmoves.emplace_back(m);
            }
        }

        // move diagonally left
        if (from.col > 0) // make sure pawn isn't on the left edge
        {
            // Initialize towards
            towards = Position{from.row + 1, from.col - 1};

            // (Case: normal)
            if (b.getPiece(towards) && b.getPiece(towards)->getColour() == opposeColour(colour))
            {
                LegalMove m;
                m.to = towards;
                // check if can promote
                if (canPromote(towards))
                {
                    m.activity = Activity::CapturePromotion;
                }
                else
                {
                    m.activity = Activity::Capture;
                }
                mylegalmoves.emplace_back(m);
            }

            // (Case: En Passant)
            else if (canEnPassant(from, towards, b))
            {
                LegalMove m;
                m.to = towards;
                m.activity = Activity::EnPassant;
                mylegalmoves.emplace_back(m);
            }
        }

        // move diagonally right
        if (from.col < 7) // make sure pawn isn't on the right edge
        {
            towards = Position{from.row + 1, from.col + 1};

            // (Case: normal)
            if (b.getPiece(towards) && b.getPiece(towards)->getColour() == opposeColour(colour))
            {
                LegalMove m;
                m.to = towards;
                // check if can promote
                if (canPromote(towards))
                {
                    m.activity = Activity::CapturePromotion;
                }
                else
                {
                    m.activity = Activity::Capture;
                }
                mylegalmoves.emplace_back(m);
            }

            // (Case: En Passant)
            else if (canEnPassant(from, towards, b))
            {
                LegalMove m;
                m.to = towards;
                m.activity = Activity::EnPassant;
                mylegalmoves.emplace_back(m);
            }
        }
    }

    // -- if colour is white --
    else
    {
        // check if pawn is at the edge
        if (from.row == 0)
        {
            return mylegalmoves;
        }

        // move one step forward
        towards = Position{from.row - 1, from.col};
        if (!b.getPiece(towards))
        {
            LegalMove m;
            m.to = towards;
            // check if pawn is going towards the edge
            if (canPromote(towards))
            {
                m.activity = Activity::Promotion;
            }
            mylegalmoves.emplace_back(m);
        }

        // move two steps forward
        if (from.row - 2 >= 0)
        {
            towards = Position{from.row - 2, from.col};
            if (moveCounter == 0 &&
                !b.getPiece({from.row - 1, from.col}) &&
                !b.getPiece(towards))
            {
                LegalMove m;
                m.to = towards;
                mylegalmoves.emplace_back(m);
            }
        }

        // move diagonally left
        if (from.col > 0) // make sure pawn isn't on the left edge
        {
            towards = Position{from.row - 1, from.col - 1};

            // (Case: normal)
            if (b.getPiece(towards) && b.getPiece(towards)->getColour() == opposeColour(colour))
            {
                LegalMove m;
                m.to = towards;
                // check if can promote
                if (canPromote(towards))
                {
                    m.activity = Activity::CapturePromotion;
                }
                else
                {
                    m.activity = Activity::Capture;
                }
                mylegalmoves.emplace_back(m);
            }

            // (Case: En Passant)
            else if (canEnPassant(from, towards, b))
            {
                LegalMove m;
                m.to = towards;
                m.activity = Activity::EnPassant;
                mylegalmoves.emplace_back(m);
            }
        }

        // move diagonally right
        if (from.col < 7) // make sure pawn isn't on the right edge
        {
            towards = Position{from.row - 1, from.col + 1};

            // (Case: normal)
            if (b.getPiece(towards) && b.getPiece(towards)->getColour() == opposeColour(colour))
            {
                LegalMove m;
                m.to = towards;
                // check if can promote
                if (canPromote(towards))
                {
                    m.activity = Activity::CapturePromotion;
                }
                else
                {
                    m.activity = Activity::Capture;
                }
                mylegalmoves.emplace_back(m);
            }

            // (Case: En Passant)
            else if (canEnPassant(from, towards, b))
            {
                LegalMove m;
                m.to = towards;
                m.activity = Activity::EnPassant;
                mylegalmoves.emplace_back(m);
            }
        }
    }

    return mylegalmoves;
}

bool Pawn::canEnPassant(Position from, Position to, const Board &b) const
{
    // make sure from and to are valid coordinates
    if (from.row < 0 || from.row >= 8 || from.col < 0 || from.col >= 8)
    {
        return false;
    }
    if (to.row < 0 || to.row >= 8 || to.col < 0 || to.col >= 8)
    {
        return false;
    }

    // check if from and to are diagonal
    if (std::abs(from.row - to.row) != 1 || std::abs(from.col - to.col) != 1)
    {
        return false;
    }

    int adjacent_direction = from.col - to.col;
    int adjacent;

    // direction to the right
    if (adjacent_direction == -1)
    {
        adjacent = from.col + 1;
    }

    // direction to the left
    else
    {
        adjacent = from.col - 1;
    }

    // check if adjacent to from is pawn of opponent colour, movecounter only once, etc.
    if (b.getPiece({from.row, adjacent}) &&
        b.getPiece({from.row, adjacent})->getType() == PieceType::Pawn &&
        b.getPiece({from.row, adjacent})->getColour() == opposeColour(colour) &&
        !b.getPiece(to))
    {
        // check if directly next move
        Pawn *mypawn = dynamic_cast<Pawn *>(b.getPiece({from.row, adjacent})); // since PieceType::Pawn, we know dynamic cast works
        if (mypawn->getTwoStep_MoveCounter() == b.getMoveCounter())
        {
            return true;
        }
    }

    // Otherwise
    return false;
}

bool Pawn::canPromote(Position pos) const
{
    // if colour is white
    if (colour == Colour::White && pos.row == 0)
    {
        return true;
    }

    // if colour is black
    else if (colour == Colour::Black && pos.row == 7)
    {
        return true;
    }

    return false;
}

std::unique_ptr<Piece> Pawn::clone() const
{
    return std::make_unique<Pawn>(*this);
}

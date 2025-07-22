#include "pawn.h"
#include <stdlib.h>

Pawn::Pawn(Colour colour) : Piece{colour, PieceType::Pawn} {}

std::vector<LegalMove> Pawn::getLegalMovesImpl(const Position &from, const Board &b)
{
    std::vector<LegalMove> mylegalmoves;
    Position towards;
    LegalMove m;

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
        if (b.getPiece(towards)->getType() == PieceType::Nothing)
        {
            m.to = towards;
            // check if pawn is going towards the edge
            if (canPromote(towards))
            {
                m.activity = Activity::Promotion;
            }
            mylegalmoves.emplace_back(m);
        }

        // move two steps forward
        towards = Position{from.row + 2, from.col};
        if (moveCounter == 0 &&
            b.getPiece({from.row + 1, from.col})->getType() == PieceType::Nothing &&
            b.getPiece(towards)->getType() == PieceType::Nothing)
        {
            m.to = towards;
            mylegalmoves.emplace_back(m);
        }

        // move diagonally left
        towards = Position{from.row + 1, from.col - 1};

        // (Case: normal)
        if (b.getPiece(towards)->getType() != PieceType::Nothing && b.getPiece(towards)->getColour() == opposeColour(colour))
        {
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
            m.to = towards;
            m.activity = Activity::EnPassant;
            mylegalmoves.emplace_back(m);
        }

        // move diagonally right
        towards = Position{from.row + 1, from.col + 1};

        // (Case: normal)
        if (b.getPiece(towards)->getType() != PieceType::Nothing && b.getPiece(towards)->getColour() == opposeColour(colour))
        {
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
            m.to = towards;
            m.activity = Activity::EnPassant;
            mylegalmoves.emplace_back(m);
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
        if (b.getPiece(towards)->getType() == PieceType::Nothing)
        {
            m.to = towards;
            // check if pawn is going towards the edge
            if (canPromote(towards))
            {
                m.activity = Activity::Promotion;
            }
            mylegalmoves.emplace_back(m);
        }

        // move two steps forward
        towards = Position{from.row - 2, from.col};
        if (moveCounter == 0 &&
            b.getPiece({from.row - 1, from.col})->getType() == PieceType::Nothing &&
            b.getPiece(towards)->getType() == PieceType::Nothing)
        {
            m.to = towards;
            mylegalmoves.emplace_back(m);
        }

        // move diagonally left
        towards = Position{from.row - 1, from.col - 1};

        // (Case: normal)
        if (b.getPiece(towards)->getType() != PieceType::Nothing && b.getPiece(towards)->getColour() == opposeColour(colour))
        {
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
            m.to = towards;
            m.activity = Activity::EnPassant;
            mylegalmoves.emplace_back(m);
        }

        // move diagonally right
        towards = Position{from.row - 1, from.col + 1};

        // (Case: normal)
        if (b.getPiece(towards)->getType() != PieceType::Nothing && b.getPiece(towards)->getColour() == opposeColour(colour))
        {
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
            m.to = towards;
            m.activity = Activity::EnPassant;
            mylegalmoves.emplace_back(m);
        }
    }

    return mylegalmoves;
}

bool Pawn::canEnPassant(Position from, Position to, const Board &b) const
{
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
    if (b.getPiece({from.row, adjacent})->getType() == PieceType::Pawn &&
        b.getPiece({from.row, adjacent})->getColour() == opposeColour(colour) &&
        b.getPiece({from.row, adjacent})->getMoveCounter() == 1 &&
        b.getPiece(to)->getType() == PieceType::Nothing)
    {
        return true;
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

std::unique_ptr<Piece> Pawn::clone() const {
    return std::make_unique<Pawn>(*this);
}

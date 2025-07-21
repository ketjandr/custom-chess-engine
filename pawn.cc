#include "pawn.h"
#include <stdlib.h>

Pawn::Pawn(Colour colour) : Piece{colour, PieceType::Pawn} {}

std::vector<LegalMove> Pawn::getLegalMovesImpl(const Position &from, const Board &b) // HAS NOT ACCOUNT FOR OUT OF BOUNDS
{
    std::vector<LegalMove> mylegalmoves;
    Position towards;
    LegalMove m;

    // -- if colour is white --
    if (b.getPiece(from)->getColour() == Colour::White)
    {
        // move one step forward
        towards = Position{from.row + 1, from.col};
        if (b.getPiece(towards)->getType() == PieceType::Nothing)
        {
            m.to = towards;
            mylegalmoves.emplace_back(m);
        }

        // move two steps forward
        // TODO: make sure no piece is blocking when moving 2 steps
        towards = Position{from.row + 2, from.col};
        if (movecounter == 0 && b.getPiece(towards)->getType() == PieceType::Nothing)
        {
            m.to = towards;
            mylegalmoves.emplace_back(m);
        }

        // move diagonally left
        char move_col_left = from.col - 1;
        towards = Position{from.row + 1, move_col_left};

        // (Case: normal)
        if (b.getPiece(towards)->getType() != PieceType::Nothing && b.getPiece(towards)->getColour() == opposeColour(colour))
        {
            m.to = towards;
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
        char move_col_right = from.col + 1;
        towards = Position{from.row + 1, move_col_right};

        // (Case: normal)
        if (b.getPiece(towards)->getType() != PieceType::Nothing && b.getPiece(towards)->getColour() == opposeColour(colour))
        {
            m.to = towards;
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

    // -- if colour is black --
    else
    {
        // move one step forward
        towards = Position{from.row - 1, from.col};
        if (b.getPiece(towards)->getType() == PieceType::Nothing)
        {
            m.to = towards;
            mylegalmoves.emplace_back(m);
        }

        // move two steps forward 
        // TODO: make sure no piece is blocking when moving 2 steps
        towards = Position{from.row - 2, from.col};
        if (movecounter == 0 && b.getPiece(towards)->getType() == PieceType::Nothing)
        {
            m.to = towards;
            mylegalmoves.emplace_back(m);
        }

        // move diagonally left
        char move_col_left = from.col - 1;
        towards = Position{from.row - 1, move_col_left};

        // (Case: normal)
        if (b.getPiece(towards)->getType() != PieceType::Nothing && b.getPiece(towards)->getColour() == opposeColour(colour))
        {
            m.to = towards;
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
        char move_col_right = from.col + 1;
        towards = Position{from.row - 1, move_col_right};

        // (Case: normal)
        if (b.getPiece(towards)->getType() != PieceType::Nothing && b.getPiece(towards)->getColour() == opposeColour(colour))
        {
            m.to = towards;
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

bool Pawn::canEnPassant(Position from, Position to, const Board &b) const // HAS NOT ACCOUNT FOR OUT OF BOUNDS
{
    // check if from and to are diagonal
    if (std::abs(from.row - to.row) != 1 || std::abs(from.col - to.col) != 1)
    {
        return false;
    }

    int adjacent_direction = from.col - to.col;
    char adjacent;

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
    return false;
}

bool Pawn::canPromote(Position pos) const
{
    // if colour is white
    if (colour == Colour::White && pos.row == 7)
    {
        return true;
    }

    // if colour is black
    else if (colour == Colour::Black && pos.row == 0)
    {
        return true;
    }

    return false;
}

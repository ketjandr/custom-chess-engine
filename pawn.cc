#include "pawn.h"
#include <stdlib.h>

Pawn::Pawn(Colour colour) : Piece{colour, PieceType::Pawn} {}

int Pawn::getMoveCounter()
{
    return movecounter;
}

std::vector<LegalMove> Pawn::getLegalMovesImpl(const Position &from, const Board &b)
{
    std::vector<LegalMove> mylegalmoves;
    Position towards;
    LegalMove m;
    // m.activity = Activity::Nothing;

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
        if (movecounter == 0)
        {
            towards = Position{from.row + 2, from.col};
            m.to = towards;
            mylegalmoves.emplace_back(m);
        }

        // move diagonally left (have to consider En Passant but havent)
        char move_col_left = from.col - 1;
        towards = Position{from.row + 1, move_col_left};
        if (b.getPiece(towards)->getType() != PieceType::Nothing)
        {
            m.to = towards;
            mylegalmoves.emplace_back(m);
        }

        // move diagonally right (have to consider En Passant but havent)
        char move_col_right = from.col + 1;
        towards = Position{from.row + 1, move_col_right};
        if (b.getPiece(towards)->getType() != PieceType::Nothing)
        {
            m.to = towards;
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
        if (movecounter == 0)
        {
            towards = Position{from.row - 2, from.col};
            m.to = towards;
            mylegalmoves.emplace_back(m);
        }

        // move diagonally left (have to consider En Passant but havent)
        char move_col_left = from.col - 1;
        towards = Position{from.row - 1, move_col_left};
        if (b.getPiece(towards)->getType() != PieceType::Nothing)
        {
            m.to = towards;
            mylegalmoves.emplace_back(m);
        }

        // move diagonally right (have to consider En Passant but havent)
        char move_col_right = from.col + 1;
        towards = Position{from.row - 1, move_col_right};
        if (b.getPiece(towards)->getType() != PieceType::Nothing)
        {
            m.to = towards;
            mylegalmoves.emplace_back(m);
        }
    }

    return mylegalmoves;
}

Colour opposeColour(const Colour c)
{
    if (c == Colour::Black)
    {
        return Colour::White;
    }
    else if (c == Colour::White)
    {
        return Colour::Black;
    }
    else
    {
        return c;
    }
}

bool Pawn::canEnPassant(Position from, Position to, const Board &b) const
{
    // check if from and to are diagonal
    if (std::abs(from.row - to.row) != 1 || std::abs(from.col - to.col) != 1)
    {
        return false;
    }

    // check if adjacent to from is pawn of opponent colour
    int adjacent_direction = from.row - to.row;
}
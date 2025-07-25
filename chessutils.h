#ifndef CHESSUTILS_H
#define CHESSUTILS_H

#include <iostream>

// === Constants ===
const int GRID_LENGTH = 8;

// === Enums ===
enum class Colour
{
    Black,
    White
};

enum class PieceType
{
    Pawn,
    Bishop,
    Knight,
    Rook,
    King,
    Queen
};

enum class Action
{
    Nothing,
    Capture,
    Check,
    AvoidCapture,
    CaptureCheck,
    AvoidCaptureCapture,
    AvoidCaptureCheck,
    AvoidCaptureCaptureCheck
};

enum class Activity
{
    EnPassant,
    Castling,
    Promotion,
    CapturePromotion,
    Capture,
    Nothing
};

// === Structs ===
struct Position
{
    int row; // rows are 0-7
    int col; // cols are 0-7

    // Comparison operator
    bool operator==(const Position &other) const
    {
        return row == other.row && col == other.col;
    }
};

struct Move
{
    Position from;
    Position to;
    PieceType promote_to = PieceType::Pawn;
};

struct LegalMove
{
    Position to;
    Activity activity = Activity::Nothing;
    Action action = Action::AvoidCapture;
    PieceType promote_to = PieceType::Pawn;
};

struct PieceMove // NEW
{
    Position from;
    LegalMove lm;
};

inline PieceType charToPieceType(char pieceChar)
{
    pieceChar = std::tolower(pieceChar);
    if (pieceChar == 'k')
        return PieceType::King;
    else if (pieceChar == 'q')
        return PieceType::Queen;
    else if (pieceChar == 'r')
        return PieceType::Rook;
    else if (pieceChar == 'b')
        return PieceType::Bishop;
    else if (pieceChar == 'n')
        return PieceType::Knight;
    else if (pieceChar == 'p')
        return PieceType::Pawn;
    return PieceType::Pawn;
}

inline char pieceTypeToChar(PieceType type)
{
    if (type == PieceType::King)
        return 'k';
    else if (type == PieceType::Queen)
        return 'q';
    else if (type == PieceType::Rook)
        return 'r';
    else if (type == PieceType::Bishop)
        return 'b';
    else if (type == PieceType::Knight)
        return 'n';
    else if (type == PieceType::Pawn)
        return 'p';
    return '?';
}

// == Helper Functions ==
inline Colour opposeColour(const Colour c)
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

#endif

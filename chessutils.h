#ifndef CHESSUTILS_H
#define CHESSUTILS_H

#include <iostream>

// === Enums ===
enum class Colour {
    Black,
    White
};

enum class PieceType {
    Pawn,
    Bishop,
    Knight,
    Rook,
    King,
    Queen,
    Nothing
};

enum class Action {
    Capture,
    Check,
    CaptureCheck,
    AvoidCapture,
    AvoidCaptureCapture,
    AvoidCaptureCaptureCheck
};

// === Structs ===
struct Position {
    int row;
    char col;

    // Comparison operator
    bool operator==(const Position &other) const {
        return row == other.row && col == other.col;
    }

    // Optional: order if using Position as key in map
    bool operator<(const Position &other) const {
        return (row < other.row) || (row == other.row && col < other.col);
    }
};

struct Move {
    Position from;
    Position to;
    PieceType promote_to = PieceType::Nothing;
};

struct LegalMove {
    Position to;
    bool isEnPassant = false;
    bool isCastling = false;
    bool isPromotion = false;
    Action action = Action::AvoidCapture;
};

#endif

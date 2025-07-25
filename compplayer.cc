#include "compplayer.h"

CompPlayer::CompPlayer(Colour colour, const Board &b) : Player{colour}
{
    std::vector<Piece *> mypieces = b.getActivePieces(colour);
    int idx = 0;
    for (auto it = mypieces.begin(); it != mypieces.end(); ++it)
    {
        // update pieces
        pieces[idx] = *it;

        // look for the cell that piece is located in and update positions
        for (int i = 0; i < 8; ++i)
        {
            for (int j = 0; j < 8; ++j)
            {
                if (b.getPiece({i, j}) == *it)
                {
                    positions.emplace_back(Position{i, j});
                }
            }
        }

        // update Idx
        ++idx;
    }
}

void CompPlayer::refreshPieces(const Board &b)
{
    // clear current pieces and positions
    pieces.clear();
    positions.clear();

    // refill those pieces and positions
    std::vector<Piece *> mypieces = b.getActivePieces(colour);
    int idx = 0;
    for (auto it = mypieces.begin(); it != mypieces.end(); ++it)
    {
        // look for the cell that piece is located in and update positions
        bool check = false;
        for (int i = 0; i < 8; ++i)
        {
            for (int j = 0; j < 8; ++j)
            {
                if (b.getPiece({i, j}) == *it)
                {
                    check = true;
                    positions.emplace_back(Position{i, j});
                }
            }
        }

        // make sure piece is actually on the board
        if (check)
        {
            // update pieces
            pieces[idx] = *it;

            // update Idx
            ++idx;
        }
    }
}

Move CompPlayer::getMove(const Board &b)
{
    refreshPieces(b);
    return getMoveImpl(b);
}

// Helper Function for isAction_AvoidCapture()
bool CompPlayer::isUnderAttack(const Position &pos, const Board &b)
{
    Board tempboard = b;
    for (int i = 0; i < 8; ++i)
    {
        for (int j = 0; j < 8; ++j)
        {
            Piece *currPiece = tempboard.getPiece({i, j});
            // check if currPiece is nullptr
            if (!currPiece)
            {
                continue;
            }

            // check if friendly piece
            if (currPiece->getColour() == colour)
            {
                continue;
            }

            // loop through all legal moves of this enemy piece
            auto legalmoves = currPiece->getLegalMoves({i, j}, tempboard);
            for (auto it = legalmoves.begin(); it != legalmoves.end(); ++it)
            {
                // check if this legal move captures my piece
                if ((*it).to == pos)
                {
                    return true;
                }
            }
        }
    }
    return false;
}

bool CompPlayer::isActionCheck(const Position &from, LegalMove &lm, const Board &b)
{
    Board tempboard = b;
    Move m{from, lm.to};

    // If legal move is a promotion, set promote_to piece type
    if (lm.activity == Activity::Promotion)
    {
        m.promote_to = lm.promote_to;
    }

    // Apply the Move
    tempboard.applyMove(m, colour);

    // Classify legal move as Check if applicable
    if (tempboard.isCheck(opposeColour(colour)))
    {
        return true;
    }

    // Otherwise
    return false;
}

bool CompPlayer::isAction_AvoidCapture(const Position &from, LegalMove &lm, const Board &b)
{
    Board tempboard = b;
    Move m{from, lm.to};

    // Check if currently under attack
    if (isUnderAttack(from, tempboard))
    {
        // apply legal move
        tempboard.applyMove(m, colour);

        // Classify legal move as AvoidCapture if applicable
        if (!isUnderAttack(lm.to, tempboard))
        {
            return true;
        }
    }

    // Otherwise
    return false;
}

void CompPlayer::classifyLegalMove(const Position &from, LegalMove &lm, const Board &b)
{
    // Case 1: Capture, Checks, and Avoid Capture
    if (lm.activity == Activity::Capture && isActionCheck(from, lm, b) && isAction_AvoidCapture(from, lm, b))
    {
        lm.action = Action::AvoidCaptureCaptureCheck;
    }

    // Case 2: Capture and Checks
    else if (lm.activity == Activity::Capture && isActionCheck(from, lm, b))
    {
        lm.action = Action::CaptureCheck;
    }

    // Case 3: Capture and Avoid Capture
    else if (lm.activity == Activity::Capture && isAction_AvoidCapture(from, lm, b))
    {
        lm.action = Action::AvoidCaptureCapture;
    }

    // Case 4: Avoid Capture and Check
    else if (isActionCheck(from, lm, b) && isAction_AvoidCapture(from, lm, b))
    {
        lm.action = Action::AvoidCaptureCheck;
    }

    // Case 5: Capture ONLY
    else if (lm.activity == Activity::Capture)
    {
        lm.action = Action::Capture;
    }

    // Case 6: Checks ONLY
    else if (isActionCheck(from, lm, b))
    {
        lm.action = Action::Check;
    }

    // Case 7: Avoids Capture ONLY
    else if (isAction_AvoidCapture(from, lm, b))
    {
        lm.action = Action::AvoidCapture;
    }

    // Case 8: Nothing
    else
    {
        lm.action = Action::Nothing;
    }
}

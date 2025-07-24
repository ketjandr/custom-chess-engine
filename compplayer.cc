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
                    positions[idx] = Position{i, j};
                }
            }
        }
    }
}

Move CompPlayer::getMove(const Board &b)
{
    return getMoveImpl(b);
}

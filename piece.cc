#include "piece.h"
#include "board.h"

Piece::Piece(Colour colour, PieceType type)
    : colour{colour}, type{type} {}

int Piece::getMoveCounter()
{
  return moveCounter;
}

Colour Piece::getColour() const
{
  return colour;
}

PieceType Piece::getType() const
{
  return type;
}

std::vector<LegalMove> Piece::getLegalMoves(const Position &from, const Board &b)
{
  // Here, add the check that each move doesn't result in the king being checked
  std::vector<LegalMove> mylegalmoves = getLegalMovesImpl(from, b);
  for (auto it = mylegalmoves.begin(); it != mylegalmoves.end();)
  {
    Board tempboard = b;
    // if activity is capture
    if ((*it).activity == Activity::Capture)
    {
      tempboard.removePiece((*it).to);
      tempboard.movePiece(from, (*it).to);
    }

    // if activity is En Passant
    else if ((*it).activity == Activity::EnPassant)
    {
      tempboard.movePiece(from, (*it).to);
      // if the colour is white
      if (colour == Colour::White)
      {
        tempboard.removePiece({(*it).to.row + 1, (*it).to.col});
      }

      // if the colour is black
      else
      {
        tempboard.removePiece({(*it).to.row - 1, (*it).to.col});
      }
    }

    // if activity is Promotion or Promotion and Capture      NEED TO KNOW WHAT PIECE TO PROMOTE_TO
    // else if ((*it).activity == Activity::Promotion || (*it).activity == Activity::CapturePromotion)
    // {
    //   // if activity is CapturePromotion
    //   if ((*it).activity == Activity::CapturePromotion){
    //     tempboard.removePiece((*it).to);
    //   }

    //   tempboard.removePiece(from);
    //   tempboard.createPiece();
    // }

    // if activity is Nothing
    else if ((*it).activity == Activity::Nothing)
    {
      tempboard.movePiece(from, (*it).to);
    }

    // check if tempboard checks the king
    if (tempboard.isCheck(colour))
    {
      mylegalmoves.erase(it);
    }
    else
    {
      ++it;
    }
  }

  // return all possible legal moves
  return mylegalmoves;
}

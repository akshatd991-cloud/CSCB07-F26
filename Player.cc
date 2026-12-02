#include "Board.h"
#include "Piece.h"
#include <utility>
#include <string>
#include <unordered_map>
#include <cstdlib> 
#include "Player.h"

Player::Player(int side, Board *board) : side{side}
{
      pieces = new Piece *[17];
      isChecked = false;
      int n = 1;
      for(int i = 0; i<64; i++)
      {
          Piece *piece =board->getBoard()[i]->getOccupant();
          if(piece != nullptr && piece->getSide() == side)
          {
              if(piece->getName() == 'k' || piece->getName() == 'K')
              {
                  pieces[0] = piece;
              }
              else if (n < 16)
              {
                pieces[n] = piece;
                n++;
              }
              
          }
          
          
      }
      pieces[n] = nullptr;
      
}

//Add a destructor
Player::~Player()
{
    delete[] pieces;    
}

bool Player::scanForCheck(Piece *king, Board *board)
{
    isChecked = (king != nullptr && board != nullptr &&
                 board->isSquareAttacked(king->getPos(), 1 - king->getSide()));
    return isChecked;
}

//Get rid of a piece from our piece array
void Player::getRidOfPiece(Piece& piece)
{
    if (pieces == nullptr)
    {
        return;
    }
    
    for (int i = 0; pieces[i]!= nullptr; i++)
    {
      
      if(pieces[i] == &piece)
      {
          for(int j = i; pieces[j] != nullptr; j++)
          {
              pieces[j] = pieces[j + 1];
          }
          break;
      }
        
    }
}

Piece *Player::DoMove(int startIdx, int endIdx, Board *boardM)
{
    if (boardM == nullptr || startIdx < 0 || startIdx >= 64 ||
        endIdx < 0 || endIdx >= 64 || startIdx == endIdx) return nullptr;

    Square *start = boardM->getBoard()[startIdx];
    Square *end = boardM->getBoard()[endIdx];
    Piece *curr = start->getOccupant();
    if (curr == nullptr) return nullptr;

    Piece *displaced = end->getOccupant();
    const int startX = start->getPosX();
    const int startY = start->getPosY();
    const int endX = end->getPosX();
    const int endY = end->getPosY();
    const char name = curr->getName();
    const bool isPawn = (name == 'P' || name == 'p');
    const bool isKing = (name == 'K' || name == 'k');

    // En passant: the destination is empty, but the pawn beside the start
    // square is captured instead.
    if (isPawn && std::abs(endX - startX) == 1 && displaced == nullptr) {
        const int capturedY = endY + ((curr->getSide() == 0) ? -1 : 1);
        if (capturedY >= 0 && capturedY < 8) {
            Square *capturedSquare = boardM->getBoard()[capturedY * 8 + endX];
            Piece *candidate = capturedSquare->getOccupant();
            if (candidate != nullptr && candidate->getSide() != curr->getSide() &&
                (candidate->getName() == 'P' || candidate->getName() == 'p')) {
                displaced = candidate;
                capturedSquare->setOccupant(nullptr);
            }
        }
    }

    // Castling: moving the king two files also moves the rook over it.
    Piece *rook = nullptr;
    Square *rookStart = nullptr;
    Square *rookEnd = nullptr;
    if (isKing && std::abs(endX - startX) == 2) {
        const int rank = startY;
        if (endX > startX) {
            rookStart = boardM->getBoard()[rank * 8 + 7];
            rookEnd = boardM->getBoard()[rank * 8 + 5];
        } else {
            rookStart = boardM->getBoard()[rank * 8];
            rookEnd = boardM->getBoard()[rank * 8 + 3];
        }
        rook = rookStart->getOccupant();
    }

    start->setOccupant(nullptr);
    end->setOccupant(curr);
    curr->setHasMoved(true);

    if (rook != nullptr && rookEnd != nullptr) {
        rookStart->setOccupant(nullptr);
        rookEnd->setOccupant(rook);
        rook->setHasMoved(true);
    }

    boardM->recordMove(startIdx, endIdx, isPawn, curr->getSide());
    return displaced;
}

bool Player::getIsChecked() const
{
    return(isChecked);
}



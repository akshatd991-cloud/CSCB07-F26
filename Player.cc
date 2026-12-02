#include "Board.h"
#include "Piece.h"
#include <utility>
#include <string>
#include <unordered_map> 
#include "Player.h"

Player::Player(int side, Board *board) : side{side}
{
      pieces = new Piece *[17];
      isChecked = false;
      int n = 1;
      for(int i = 0; i<64; i++)
      {
          Piece *piece =board->getBoard()[i]->getOccupant();
          if(piece->getSide() == side)
          {
              if(piece->getName() == 'k' || piece->getName() == 'K')
              {
                  pieces[0] = piece;
              }
              else(if n<16)
              {
                pieces[n] = piece;
              }
              n++;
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
  
    isChecked = false;
    Square *KingPos = king->getPos();
    for(int i = 0; i<64; i++)
    {
        Piece *piece = board->getBoard()[i]->getOccupant();
        if(piece != nullptr && (piece->getSide() != king->getSide()))
        {
            piece->Scan(board);
            Square **moves = piece->getLegalMoves();
            if (moves != nullptr)
            {
                for (int j = 0; moves[j] != nullptr; j++)
                {  
                    if (moves[j] == KingPos)
                    {
                        isChecked = true;
                        return(isChecked);
                    }
                }
            }
    
            
            
        }
    }
    return(isChecked);
}

//Get rid of a piece from our piece array
void Player::getRidOfPiece(Piece& piece)
{
    if (pieces == nullptr)
    {
        return;
    }
    if(piece == nullptr)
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
        Board *temp = new Board(boardM); 
        Square *start = temp->getBoard()[startIdx];
        Square *end = temp->getBoard()[endIdx];
        Piece *curr = start->getOccupant();
        Piece *temp = end->getOccupant();
        if (end->getOccupant() == nullptr)
        {
              end->setOccupant(curr);
             
        }
        else
        {
                 
                end ->setOccupant(curr);
                
                
        }
        start->setOccupant(nullptr);
        return(temp);
  
}

bool Player::getIsChecked()
{
    return(isChecked());
}



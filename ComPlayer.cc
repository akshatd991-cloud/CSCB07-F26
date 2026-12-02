#include "Board.h"
#include "Piece.h"
#include <utility>
#include <string>
#include <unordered_map> 
#include "ComPlayer.h"
#include <vector>
#include <iterator>
#include <random>

ComputerPlayer::ComputerPlayer(int difficulty, int side, Board *board): Player(side, board), difficulty{difficulty} {}


int ComputerPlayer::indexSq(Board *board, Square *sq)
{
    Square **arr = board->getBoard();
    for (int i = 0; i < 64; i++)
    {
        if (arr[i] == sq) 
        {
                return i;
        }
    }
    return -1;
}

int ComputerPlayer::indexP(Board *board, Piece *piece)
{
    Square **arr = board->getBoard();
    for (int i = 0; i < 64; i++)
    {
        if (arr[i]->getOccupant() == piece) 
        {
                return i;
        }
    }
    return -1;
}

Piece **ComputerPlayer::getPieces(Board *board, int side, Piece **pieces)
{
        pieces[0] = nullptr;
        int n = 1;
        for(int i = 0; i <64; i++)
        {
                Piece *collected = board->getBoard()[i] -> getOccupant();
                if(collected != nullptr && collected->getSide() == side)
                {
                        if(collected->getName() == 'K' || collected->getName() == 'k')
                        {
                                pieces[0] = collected;
                        }
                        else if(n<16)
                        {
                        
                                pieces[n] = collected;
                                n++;
                                
                        }
                }
        }
        pieces[n] = nullptr;
        return pieces;
}

int ComputerPlayer::makeMove(int startIdx, int endIdx, Board *boardM)
{
        int points = 0;
        Square *start = boardM->getBoard()[startIdx];
        Square *end = boardM->getBoard()[endIdx];
        Piece *curr = start->getOccupant();
        if (end->getOccupant() == nullptr)
        {
              end->setOccupant(curr);
             
        }
        else
        {
                points += end->getOccupant()->getValue();
                delete end->getOccupant();
                end ->setOccupant(curr);
                
        }
        start->setOccupant(nullptr);
      
        return points;
     


}
//King piece will be initialized as the first piece always as it will never be nullptr

int ComputerPlayer::miniMax(Board *tempBoard, int depth, Piece **mypieces, Piece **enemyPieces, int botVal, int enemyVal, bool isMe)
{        
                if(depth == 0)
                {
                        return(botVal - enemyVal);
                }
                int bestScore = isMe ? -10000000 : 10000000;

                bool movesAvailable = false;
 
                for(int i = 0; mypieces[i] != nullptr; i++)
                {
                      
                        mypieces[i]->Scan(tempBoard);
                        int j = 0;
                        Square **legalMoves = mypieces[i]->getLegalMoves();
                        if (legalMoves == nullptr) 
                        {        
                                continue;
                        }
                        int side = mypieces[i]->getSide();
                        int startIdx = indexP(tempBoard, mypieces[i]);
 
                        
                        while(legalMoves[j] != nullptr)
                        {
                                
                                Board *temp2 = new Board(*tempBoard);
                                int endIdx = indexSq(tempBoard, legalMoves[j]);
                                int moveVal = makeMove(startIdx, endIdx, temp2);
                                int newBotVal = botVal;
                                int newEnemyVal = enemyVal;
                         
                                Piece *newMine[17];
                                Piece *newEnemy[17];
                         
                                getPieces(temp2, side, newMine);
                                getPieces(temp2, 1 - side, newEnemy);
                                
                                bool testM = scanForCheck(newMine[0], temp2); //Scan for check takes piece pointer 
                                if (testM == false )
                                {       
                                  
                                        movesAvailable = true;
                                        int tempScore;
                                        if (isMe)
                                        {
                                                newBotVal += moveVal;
                                                tempScore = miniMax(temp2, depth - 1, newEnemy, newMine, newBotVal, newEnemyVal, false);
                                                if (tempScore > bestScore) 
                                                {
                                                     bestScore = tempScore;
                                                }
                                        }
                                        else
                                        {
                                                newEnemyVal += moveVal;
                                                tempScore = miniMax(temp2, depth - 1, newEnemy, newMine, newBotVal, newEnemyVal, true);
                                                if (tempScore < bestScore) 
                                                {
                                                     bestScore = tempScore;
                                                }
                                        }
                                         
                                }
                                
                                delete temp2;
                                j++;
                                   
                        }
                         
                }   
               
        
         if (movesAvailable == false)
         {
                   int mateScore = 0;
                   if (scanForCheck(mypieces[0], tempBoard) == true)
                   {
                       isMe ? (mateScore = -1000000 - depth * 10) : (mateScore = 1000000 + depth * 10);
                   }
                   return(mateScore);
                 
         }
         return(bestScore);
       
        
}




Move ComputerPlayer::getNextMove(Board *tempBoard, int depth, Piece **mypieces, Piece **enemyPieces)
{        
       
        std::random_device rd;                              
        std::mt19937 generator(rd());                             
        std::uniform_int_distribution<int> distro(0, 1);  //Gets a random number between 0, 1 needed when a lot of moves have equal weight
        int bestScore = -10000000;
       
        Square *startSq = nullptr;
        Square *endSq = nullptr;
        Move bestMove{nullptr, nullptr};
        int side = mypieces[0]->getSide();
 
       

      
 
        for(int i = 0; mypieces[i] != nullptr; i++)
        {
                
                mypieces[i]->Scan(tempBoard);
                
                Square **legalMoves = mypieces[i]->getLegalMoves();
              
                if (legalMoves == nullptr)
                {
                    continue;
                }
                
                int startIdx = indexP(tempBoard, mypieces[i]);
                int j = 0;
                while(legalMoves[j] != nullptr)
                { 
                        
                        
                        
                        Board *temp2 = new Board(*tempBoard);
                        int endIdx = indexSq(tempBoard, legalMoves[j]);
                        int botVal = makeMove(startIdx, endIdx, temp2);

                        Piece *newMine[17];
                        Piece *newEnemy[17];

                        getPieces(temp2, side, newMine);
                        getPieces(temp2, 1-side, newEnemy);
                        
                        bool testM = scanForCheck(newMine[0], temp2);
                        if (testM == false)
                        {       
                                
                                int score = miniMax(temp2, depth-1, newEnemy, newMine, botVal, 0, false);
                                if (scanForCheck(newEnemy[0], temp2)) 
                                {
                                            score += 10;                         
                                }    
                                if (score > bestScore)
                                {
                                        bestScore =score;
                                        startSq = tempBoard->getBoard()[startIdx];
                                        endSq = legalMoves[j];
                                       
                                }
                                else if(score == bestScore)
                                {
                                        if (distro(generator) == 0)
                                        {
                                                startSq = tempBoard->getBoard()[startIdx];
                                                endSq = legalMoves[j];
                                        }       
                                }
                        }
                        j++;
                        delete temp2;
                                        
                         
                
                 
                }
        }
        bestMove.start = startSq;
        bestMove.end = endSq;
        return(bestMove);
}


Move ComputerPlayer::getMove(Board *gameBoard, int side)
{
        Piece *newMine[17];
        Piece *newEnemy[17];
        getPieces(gameBoard, side, newMine);
        getPieces(gameBoard, 1 - side, newEnemy);
        return getNextMove(gameBoard, difficulty, newMine, newEnemy);
}


#include "Board.h"
#include "Piece.h"
#include <utility>
#include <string>
#include <unordered_map> 
#include "ComPlayer.h"
#include <vector>
#include <iterator>


//Add constructor

//Minmax algorithm
 struct Move
        {
            Square* start;
            Square* end;
        };

static int indexSq(Board *board, Square *sq)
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

static int indexP(Board *board, Piece *piece)
{
    Square **arr = board->getBoard();
    for (int i = 0; i < 64; i++)
    {
        if (arr[i]->getOccupant == piece) 
        {
                return i;
        }
    }
    return -1;
}

Piece **getPieces(Board *board, int side, Piece **pieces)
{
        pieces[0] = nullptr;
        int n = 1;
        for(int i = 0; i <64; i++)
        {
                Piece *collected = board->getBoard()[i] -> getOccupant();
                if(collected != nullptr && collected->getSide() == side)
                {
                        if(piece->getName == "K" || piece->getName == "k")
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
        out[n] = nullptr;
}

Move getNextMove(Board *tempBoard, int depth, pieces **mypieces, pieces **enemyPieces)
{        
       
        
        int bestScore = -10000000;
       
        Square *startSq = nullptr;
        Square *endSq = nullptr;
        Move bestMove{nullptr, nullptr};
        int side = mypieces[0]->getSide();
        legalMoves = pieces[i]->getLegalMoves();
        for(int i = 0; i < 16; i++)
        {
                if(mypieces[i] = nullptr)
                {
                        continue;
                }
                mypieces[i]->scan();
                int j = 0;
                legalMoves = mypieces[i]->getLegalMoves();
                if (legalMoves == nullptr)
                {
                    continue;
                }
                while(legalMoves[j] != nullptr)
                {

                        int boardScore;
                        Board *temp2 = new Board(tempBoard);
                        int botVal = makemove(legalMoves[j], mypieces[i], temp2);
                        bool testM = scanForCheck(temp2);
                        if (testM == false)
                        {       
                                
                                int score = miniMax(temp2, difficulty-1, enemyPieces, myPieces, botVal, 0, false)
                                if (score > bestScore)
                                {
                                        bestScore =score;
                                        startSq = mypieces[i];
                                        endSq = legalMoves[j];
                                       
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

//King piece will be initialized as the first piece always as it will never be nullptr

int miniMax(Board *tempBoard, int depth, pieces **mypieces, pieces **enemyPieces, int botVal, int enemyVal, bool isMe, int bestScore)
{        
                if(depth == 0)
                {
                        return(botVal - enemyVal);
                }
        
                for(int i = 0; i < 16; i++)
                {
                       if (mypieces[i] == nullptr)
                       {     
                               continue; 
                       }
                        
                        mypieces[i]->scan();
                        int j = 0;
                        Square **legalMoves = mypieces[i]->getLegalMoves();
                        if (legalMoves == nullptr) 
                        {        
                                continue;
                        }

                        
                        while(legalMoves[j] != nullptr)
                        {
        
                                int bestScore = -100000;
                                Board *temp2 = new Board(tempBoard);
                                int moveVal = makemove(legalMoves[j], mypieces[i], temp2);
                                newBotVal = botVal;
                                newEnemyVal = enemyVal;
                                
                                
                                bool testM = scanForCheck(mypieces[0]); //Scan for check takes piece pointer 
                                if (testM == false )
                                {       
                                        if (isMe)
                                        {
                                                newBotVal += moveVal;
                                                miniMax(temp2, depth - 1, enemypieces, mypieces, newBotVal, newEnemyVal, false);
                                        }
                                        else
                                        {
                                                newEnemyVal += moveVal;
                                                miniMax(temp2, depth - 1, enemypieces, mypieces, newBotVal, newEnemyVal, true);
                                        }
                                         
                                }
                                
                                delete temp2;
                                   
                        }
                }   
        }
       
        
}
int makeMove(Square *move, Piece curr, Board *boardM)
{
        int points = 0;
        if (move->occupant = nullptr)
        {
                points = 0;
        }
        else
        {
                move ->setOccupant(curr);
                points += move->occupant->pointVal;
        }
      
        return point;
{        


}



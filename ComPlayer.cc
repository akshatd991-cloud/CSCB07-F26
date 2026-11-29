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

int getNextMove(Board *tempBoard, int depth, pieces **mypieces, pieces **enemyPieces)
{
        depth = difficulty; //Difficulty is number of moves ahead the bot can look
        legalMoves = pieces[i]->getLegalMoves();
        for(int i = 0; i < 16; i++)
        {
                
                pieces[i].scan();
                int j = 0
                legalMoves = pieces[i]->getLegalMoves();
                while(legalMoves[j] != nullptr)
                {

                        int boardScore;
                        Board *temp2 = new Board(tempBoard);
                        makemove(legalMoves[j], mypieces[i]);
                        bool testM = scanForCheck(temp2);
                        if (testM = false )
                        {       
                                miniMax(temp2, depth-1, enemyPieces, myPieces)
                        }
                        
                        delete temp2;
                        
                         
                
                 
                }
        }
}

//King piece will be initialized as the first piece always as it will never be nullptr

int miniMax(Board *tempBoard, int depth, pieces **mypieces, pieces **enemyPieces, int botVal, int enemyVal, bool isMe)
{        
                if(depth = 0)
                {
                        return(botVal - enemyVal);
                }
        
                for(int i = 0; i < 16; i++)
                {
                       if (myPieces[i] == nullptr)
                       {     
                               continue; 
                       }
                        
                        mypieces[i].scan();
                        int j = 0
                        legalMoves = mypieces[i]->getLegalMoves();
                        if (legalMoves == nullptr) 
                        {        
                                continue;
                        }

                        
                        while(legalMoves[j] != nullptr)
                        {
        
                                int boardScore;
                                Board *temp2 = new Board(tempBoard);
                                int moveVal = makemove(legalMoves[j], mypieces[i]);
                                newBotVal = botVal;
                                newEnemyVal = enemyVal;
                                
                                
                                bool testM = scanForCheck(mypieces[0]); //Scan for check takes piece pointer 
                                if (testM = false )
                                {       
                                        if (isMe)
                                        {
                                                newBotVal += moveVal;
                                        }
                                        else
                                        {
                                                newEnemyVal += moveVal;
                                        }
                                }
                                return(miniMax(
                                delete temp2;
                                   
                        }
                }   
        }
       
        
}
int makeMove(square *move, piece curr, board *boardM)
{
        int points = 0;
        if move->occupant = nullptr
        {
                points += 1;
        }
        else
        {
                setOccupant()
                point += move->occupant->pointVal;
        }
      
        return point;
{        


}



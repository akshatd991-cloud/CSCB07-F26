#include "Board.h"
#include "Piece.h"
#include <utility>
#include <string>
#include <unordered_map> 
#include "ComPlayer.h"
#include <vector>
#include <iterator>
#include <cstdlib>
#include <ctime>


//Add constructor
ComputerPlayer::ComputerPlayer(int difficulty, int side, Board *board): Player(side, board), difficulty{difficulty} {}
//Minmax algorithm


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
        Square *start = boardM->getBoard()[startIdx];
        Square *end = boardM->getBoard()[endIdx];
        Piece *moving = start->getOccupant();
        if (moving == nullptr) return 0;
        const int movingSide = moving->getSide();

        // Use the same move executor as human moves so castling, en passant,
        // moved-state tracking, and last-move history work in search copies.
        Piece *captured = DoMove(startIdx, endIdx, boardM);
        int points = (captured == nullptr) ? 0 : captured->getValue();
        delete captured;

        // The computer promotes to a queen by default.
        Piece *pieceAtEnd = end->getOccupant();
        if (pieceAtEnd != nullptr &&
            (pieceAtEnd->getName() == 'P' || pieceAtEnd->getName() == 'p') &&
            ((pieceAtEnd->getSide() == 0 && end->getPosY() == 7) ||
             (pieceAtEnd->getSide() == 1 && end->getPosY() == 0))) {
                int side = pieceAtEnd->getSide();
                delete pieceAtEnd;
                end->setOccupant(new Queen(side, end));
                end->getOccupant()->setHasMoved(true);
        }
        // Give a small preference to moves that put the opposing king in check.
        if (boardM->isInCheck(1 - movingSide)) points += 2;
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
                                if (score >= bestScore)
                                {
                                        bestScore =score;
                                        startSq = tempBoard->getBoard()[startIdx];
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


Move ComputerPlayer::getMove(Board *gameBoard, int side)
{
        Piece *newMine[17];
        Piece *newEnemy[17];
        getPieces(gameBoard, side, newMine);
        getPieces(gameBoard, 1 - side, newEnemy);

        // Level 1: choose uniformly from the legal moves that do not leave
        // this player's king in check.
        if (difficulty <= 1) {
                static bool seeded = false;
                if (!seeded) { std::srand(static_cast<unsigned int>(std::time(nullptr))); seeded = true; }
                std::vector<Move> choices;
                for (int i = 0; newMine[i] != nullptr; ++i) {
                        Piece* piece = newMine[i];
                        piece->Scan(gameBoard);
                        Square** legal = piece->getLegalMoves();
                        if (legal == nullptr) continue;
                        int from = indexP(gameBoard, piece);
                        for (int j = 0; legal[j] != nullptr; ++j) {
                                int to = indexSq(gameBoard, legal[j]);
                                Board test(*gameBoard);
                                Piece* captured = DoMove(from, to, &test);
                                delete captured;
                                if (!test.isInCheck(side)) choices.push_back({gameBoard->getBoard()[from], gameBoard->getBoard()[to]});
                        }
                }
                if (choices.empty()) return {nullptr, nullptr};
                return choices[static_cast<std::size_t>(std::rand()) % choices.size()];
        }
        return getNextMove(gameBoard, difficulty, newMine, newEnemy);
}


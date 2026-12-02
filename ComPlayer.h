#ifndef COMPLAYER_H
#define COMPLAYER_H
#include "Player.h"
#include "Square.h"
#include "Piece.h"
#include "Board.h"

struct Move
{
    Square* start;
    Square* end;
};

class ComputerPlayer: public Player{
    int difficulty; 
    int indexSq(Board *board, Square *sq);                       
    int indexP(Board *board, Piece *piece);                      
    Piece **getPieces(Board *board, int side, Piece **pieces);   
    Move getNextMove(Board *tempBoard, int depth, Piece **mypieces, Piece **enemyPieces);
    int miniMax(Board *tempBoard, int depth, Piece **mypieces, Piece **enemyPieces, int botVal, int enemyVal, bool isMe);
    int makeMove(int startIdx, int endIdx, Board *boardM);
    Move BotMove(Board *gameBoard, int side, int difficulty);
    public:
        ComputerPlayer(int difficulty, int side, Board *board);
        Move getMove(Board *board, int side);
};

#endif

#ifndef GAMEMASTER_H
#define GAMEMASTER_H
#include <iostream>
#include "Board.h"
#include "Player.h"
#include "ComPlayer.h"
#include "HumanPlayer.h"
#include <string>

class GameMaster{
    Board *gameBoard;
    bool isPlaying;
    int turn;
    Player *player1, *player2;
    ComputerPlayer *bot1, *bot2;

    public:
        GameMaster();
        ~GameMaster();
        Piece *findKing(Board *board, int side);
        bool hasLegal(Board *board, Player *player, int side);
        bool checkMate(Board *board, Player *next, int nextSide);
        void drawBoard();
        bool checkMate();
        void startGame(std::string p1, std::string p2);
        void endGame();
        void nextMove();
        bool getIsPlaying();
        void Resign();
        float whitePoints;
        float blackPoints;
};

#endif

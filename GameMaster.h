#ifndef GAMEMASTER_H
#define GAMEMASTER_H
#include <iostream>
#include "Board.h"
#include "Player.h"
#include "ComPlayer.h"
#include "HumanPlayer.h"
#include <string>

class GameMaster{
    private:
    Board *gameBoard;
    bool isPlaying;
    int turn;
    Player *player1, *player2;
    ComputerPlayer *bot1, *bot2;
    double whiteScore, blackScore;
    bool finishByCheckmate;
    bool customSetup;

    bool executeMove(int startIndex, int endIndex, int side, char promotion);
    void promotePawn(int endIndex, int side, char promotion);

    public:
        GameMaster();
        ~GameMaster();
        Piece *findKing(Board *board, int side);
        bool hasLegal(Board *board, Player *player, int side);
        bool checkMate(Board *board, Player *next, int nextSide);
        void drawBoard();
        void startGame(std::string p1, std::string p2);
        void endGame();
        void nextMove();
        bool getIsPlaying();
        void Resign();
        bool setupPlace(char piece, const std::string& square);
        bool setupRemove(const std::string& square);
        bool setupSetTurn(const std::string& colour);
        bool setupValid() const;
        void printScore() const;
        bool isInSetup() const;
        void finishSetup();
        bool isCurrentTurnHuman() const;
};

#endif

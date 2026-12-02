#ifndef PLAYER_H
#define PLAYER_H
#include "Piece.h"

class Player{
    Piece **pieces;
    bool isChecked;
    int side;

    public:
        Player(int side, Board *board);
        ~Player();
        
        void scanForCheck(); //Change this it should return  a bool and take a board as input
        void getRidOfPiece(Piece& piece);
        bool getIsChecked() const;
};

#endif

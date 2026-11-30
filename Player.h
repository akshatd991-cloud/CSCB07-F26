#ifndef PLAYER_H
#define PLAYER_H
#include "Piece.h"

class Player{
    Piece **pieces;
    bool isChecked;
    

    public:
        Player();
        void scanForCheck(); //Change this it should return  a bool and take a board as input
        void deletePiece(Piece& piece);
        bool getIsChecked() const;
};

#endif

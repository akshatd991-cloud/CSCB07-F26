#ifndef PLAYER_H
#define PLAYER_H
#include "Piece.h"

class Player{
    Piece **pieces;
    bool isChecked;
    int side;

    public:
        Player(int side, Board *board);
        virtual ~Player();
        
        bool scanForCheck(Piece *king, Board *board); 
        void getRidOfPiece(Piece& piece);
        bool getIsChecked() const;
        Piece *DoMove(int startIdx, int endIdx, Board *boardM);
};

#endif

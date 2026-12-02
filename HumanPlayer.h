#ifndef HUMANPLAYER_H
#define HUMANPLAYER_H
#include "Player.h"

class Board;

class HumanPlayer : public Player {
public:
    HumanPlayer(int side, Board *board) : Player(side, board) {}
};

#endif

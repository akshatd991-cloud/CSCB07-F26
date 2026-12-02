#ifndef BOARD_H
#define BOARD_H
#include "Square.h"

class Board{
    Square** boardArr;
    int lastMoveFrom;
    int lastMoveTo;
    bool lastMoveWasPawn;
    int lastMoveSide;

    void clearBoard();

    public:
        Board();
        Board(const Board &other);
        Board(Board &&other);
        Board &operator=(const Board &other);
        Board &operator=(Board &&other);
        ~Board();
        bool isCheck();

        Square* findKing(int side);
        bool isSquareAttacked(Square* square, int attackingSide);
        bool isInCheck(int side);
        void recordMove(int from, int to, bool wasPawn, int side);
        int getLastMoveFrom() const;
        int getLastMoveTo() const;
        bool getLastMoveWasPawn() const;
        int getLastMoveSide() const;

        Square** getBoard();
        Square** getBoard() const;
        void setupBoard();
        void clearPosition();
};

std::ostream& operator<<(std::ostream& out, const Board& board);
std::ostream& operator<<(std::ostream& out, Board* board);

#endif

#ifndef BOARD_H
#define BOARD_H
#include "Square.h"

class Board{
    Square** boardArr;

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

        Square** getBoard();
        Square** getBoard() const;
        void setupBoard();
};

std::ostream& operator<<(std::ostream& out, const Board& board);
std::ostream& operator<<(std::ostream& out, Board* board);

#endif

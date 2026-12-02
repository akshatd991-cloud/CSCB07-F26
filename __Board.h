
#ifndef BOARD_H
#define BOARD_H

#include "Square.h"

class Board {
    Square** boardArr;

    // Information about the last move (used for En Passant)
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

    // King and check detection
    Square* findKing(int side);
    bool isSquareAttacked(Square* square, int attackingSide);
    bool isInCheck(int side);

    // Last move information
    void recordMove(int from, int to, bool wasPawn, int side);

    int getLastMoveFrom() const;
    int getLastMoveTo() const;
    bool getLastMoveWasPawn() const;
    int getLastMoveSide() const;

    // Board operations
    Square** getBoard();
    Square** getBoard() const;

    void setupBoard();
};

std::ostream& operator<<(std::ostream& out, const Board& board);
std::ostream& operator<<(std::ostream& out, Board* board);

#endif

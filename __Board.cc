
#include "Board.h"
#include "Piece.h"
#include "Square.h"
#include <utility>
#include <string>
#include <unordered_map>
#include <cstdlib>
#include <algorithm>

// Constructor
Board::Board()
    : boardArr{new Square*[64]},
      lastMoveFrom{-1},
      lastMoveTo{-1},
      lastMoveWasPawn{false},
      lastMoveSide{-1}
{
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 8; ++j) {
            boardArr[8 * i + j] = new Square(j, i);
        }
    }
}

// Copy Constructor
Board::Board(const Board &other)
    : boardArr{new Square*[64]},
      lastMoveFrom{other.lastMoveFrom},
      lastMoveTo{other.lastMoveTo},
      lastMoveWasPawn{other.lastMoveWasPawn},
      lastMoveSide{other.lastMoveSide}
{
    for (int i = 0; i < 64; ++i) {
        boardArr[i] = new Square(*other.boardArr[i]);
    }

    for (int i = 0; i < 64; ++i) {
        Piece *p = other.boardArr[i]->getOccupant();

        if (p != nullptr) {
            boardArr[i]->setOccupant(p->clone(boardArr[i]));
        }
    }
}

// Move Constructor
Board::Board(Board &&other)
    : boardArr{other.boardArr},
      lastMoveFrom{other.lastMoveFrom},
      lastMoveTo{other.lastMoveTo},
      lastMoveWasPawn{other.lastMoveWasPawn},
      lastMoveSide{other.lastMoveSide}
{
    other.boardArr = nullptr;
    other.lastMoveFrom = -1;
    other.lastMoveTo = -1;
    other.lastMoveWasPawn = false;
    other.lastMoveSide = -1;
}

// Copy Assignment Operator
Board &Board::operator=(const Board &other) {
    if (&other == this) {
        return *this;
    }

    Square **newBoard = new Square*[64];

    for (int i = 0; i < 64; ++i) {
        newBoard[i] = new Square(*other.boardArr[i]);
    }

    for (int i = 0; i < 64; ++i) {
        Piece *piece = other.boardArr[i]->getOccupant();

        if (piece != nullptr) {
            newBoard[i]->setOccupant(piece->clone(newBoard[i]));
        }
    }

    clearBoard();

    if (boardArr != nullptr) {
        for (int i = 0; i < 64; ++i) {
            delete boardArr[i];
        }

        delete[] boardArr;
    }

    boardArr = newBoard;

    lastMoveFrom = other.lastMoveFrom;
    lastMoveTo = other.lastMoveTo;
    lastMoveWasPawn = other.lastMoveWasPawn;
    lastMoveSide = other.lastMoveSide;

    return *this;
}

// Move Assignment Operator
Board &Board::operator=(Board &&other) {
    if (&other == this) {
        return *this;
    }

    clearBoard();

    if (boardArr != nullptr) {
        for (int i = 0; i < 64; ++i) {
            delete boardArr[i];
        }

        delete[] boardArr;
    }

    boardArr = other.boardArr;

    other.boardArr = nullptr;

    lastMoveFrom = other.lastMoveFrom;
    lastMoveTo = other.lastMoveTo;
    lastMoveWasPawn = other.lastMoveWasPawn;
    lastMoveSide = other.lastMoveSide;

    other.lastMoveFrom = -1;
    other.lastMoveTo = -1;
    other.lastMoveWasPawn = false;
    other.lastMoveSide = -1;

    return *this;
}

// Destructor
Board::~Board() {
    clearBoard();

    if (boardArr != nullptr) {
        for (int i = 0; i < 64; ++i) {
            delete boardArr[i];
        }

        delete[] boardArr;
    }
}

// Clear all pieces from the board
void Board::clearBoard() {
    if (boardArr == nullptr) {
        return;
    }

    for (int i = 0; i < 64; ++i) {
        if (boardArr[i]->getOccupant() != nullptr) {
            delete boardArr[i]->getOccupant();
            boardArr[i]->setOccupant(nullptr);
        }
    }
}

// Get board
Square** Board::getBoard() {
    return boardArr;
}

Square** Board::getBoard() const {
    return boardArr;
}

// Setup a classic chess board
void Board::setupBoard() {
    clearBoard();

    // Reset last move information
    lastMoveFrom = -1;
    lastMoveTo = -1;
    lastMoveWasPawn = false;
    lastMoveSide = -1;

    const std::unordered_map<int, char> board = {
        {0, 'R'},
        {1, 'N'},
        {2, 'B'},
        {3, 'Q'},
        {4, 'K'},
        {5, 'B'},
        {6, 'N'},
        {7, 'R'},

        {56, 'R'},
        {57, 'N'},
        {58, 'B'},
        {59, 'Q'},
        {60, 'K'},
        {61, 'B'},
        {62, 'N'},
        {63, 'R'}
    };

    for (int i = 0; i < 64; ++i) {
        if (board.contains(i)) {
            switch (board.at(i)) {
                case 'R':
                    boardArr[i]->setOccupant(
                        new Rook((i < 32) ? 0 : 1, boardArr[i])
                    );
                    break;

                case 'N':
                    boardArr[i]->setOccupant(
                        new Knight((i < 32) ? 0 : 1, boardArr[i])
                    );
                    break;

                case 'B':
                    boardArr[i]->setOccupant(
                        new Bishop((i < 32) ? 0 : 1, boardArr[i])
                    );
                    break;

                case 'Q':
                    boardArr[i]->setOccupant(
                        new Queen((i < 32) ? 0 : 1, boardArr[i])
                    );
                    break;

                case 'K':
                    boardArr[i]->setOccupant(
                        new King((i < 32) ? 0 : 1, boardArr[i])
                    );
                    break;

                default:
                    break;
            }
        }
    }

    // White Pawns
    for (int i = 8; i < 16; ++i) {
        boardArr[i]->setOccupant(
            new Pawn(0, boardArr[i])
        );
    }

    // Black Pawns
    for (int i = 48; i < 56; ++i) {
        boardArr[i]->setOccupant(
            new Pawn(1, boardArr[i])
        );
    }
}

// Find the King of a given side
Square* Board::findKing(int side) {
    for (int i = 0; i < 64; ++i) {
        Piece* piece = boardArr[i]->getOccupant();

        if (piece != nullptr &&
            piece->getSide() == side &&
            (piece->getName() == 'K' ||
             piece->getName() == 'k')) {
            return boardArr[i];
        }
    }

    return nullptr;
}

// Check whether a square is attacked by a given side
bool Board::isSquareAttacked(Square* square, int attackingSide) {
    if (square == nullptr || boardArr == nullptr) {
        return false;
    }

    const int tx = square->getPosX();
    const int ty = square->getPosY();

    for (int i = 0; i < 64; ++i) {
        Piece* piece = boardArr[i]->getOccupant();

        if (piece == nullptr ||
            piece->getSide() != attackingSide) {
            continue;
        }

        const int x = boardArr[i]->getPosX();
        const int y = boardArr[i]->getPosY();

        const int dx = tx - x;
        const int dy = ty - y;

        const char name = piece->getName();

        // Pawns attack diagonally
        if (name == 'P' || name == 'p') {
            const int direction =
                (attackingSide == 0) ? 1 : -1;

            if (std::abs(dx) == 1 && dy == direction) {
                return true;
            }
        }

        // Knights
        else if (name == 'N' || name == 'n') {
            if ((std::abs(dx) == 1 &&
                 std::abs(dy) == 2) ||
                (std::abs(dx) == 2 &&
                 std::abs(dy) == 1)) {
                return true;
            }
        }

        // Kings
        else if (name == 'K' || name == 'k') {
            if (std::max(std::abs(dx), std::abs(dy)) == 1) {
                return true;
            }
        }

        // Bishops, Rooks and Queens
        else {
            const bool diagonal =
                std::abs(dx) == std::abs(dy) && dx != 0;

            const bool straight =
                (dx == 0) != (dy == 0);

            const bool canDiagonal =
                (name == 'B' || name == 'b' ||
                 name == 'Q' || name == 'q');

            const bool canStraight =
                (name == 'R' || name == 'r' ||
                 name == 'Q' || name == 'q');

            if ((diagonal && canDiagonal) ||
                (straight && canStraight)) {

                const int stepX =
                    (dx == 0) ? 0 : (dx > 0 ? 1 : -1);

                const int stepY =
                    (dy == 0) ? 0 : (dy > 0 ? 1 : -1);

                int cx = x + stepX;
                int cy = y + stepY;

                bool blocked = false;

                while (cx != tx || cy != ty) {
                    if (boardArr[cy * 8 + cx]->getOccupant()
                        != nullptr) {
                        blocked = true;
                        break;
                    }

                    cx += stepX;
                    cy += stepY;
                }

                if (!blocked) {
                    return true;
                }
            }
        }
    }

    return false;
}

// Check whether a given side is in check
bool Board::isInCheck(int side) {
    Square* king = findKing(side);

    return king != nullptr &&
           isSquareAttacked(king, 1 - side);
}

// Check whether either King is in check
bool Board::isCheck() {
    return isInCheck(0) || isInCheck(1);
}

// Record the last move
void Board::recordMove(int from, int to, bool wasPawn, int side) {
    lastMoveFrom = from;
    lastMoveTo = to;
    lastMoveWasPawn = wasPawn;
    lastMoveSide = side;
}

// Get last move information
int Board::getLastMoveFrom() const {
    return lastMoveFrom;
}

int Board::getLastMoveTo() const {
    return lastMoveTo;
}

bool Board::getLastMoveWasPawn() const {
    return lastMoveWasPawn;
}

int Board::getLastMoveSide() const {
    return lastMoveSide;
}

// Output board
std::ostream& operator<<(std::ostream& out, const Board& board) {
    Square** arr = board.getBoard();

    Piece* current;

    for (int i = 7; i >= 0; --i) {
        out << (i + 1) << " ";

        for (int j = 0; j < 8; ++j) {
            current = arr[8 * i + j]->getOccupant();

            if (current == nullptr) {
                out << (((i + j) % 2 == 1) ? " " : "_");
            } else {
                out << current->getName();
            }
        }

        out << std::endl;
    }

    out << "  abcdefgh" << std::endl;

    return out;
}

// Output board pointer
std::ostream& operator<<(std::ostream& out, Board* board) {
    if (board == nullptr) {
        return out;
    }

    return out << *board;
}

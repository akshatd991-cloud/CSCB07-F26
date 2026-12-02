#include "Piece.h"
#include "Square.h"
#include "Board.h"
#include <cstdlib>

namespace {
// Add all reachable squares in a set of directions. Sliding pieces stop at
// the first occupied square; an enemy square can be captured, a friendly one
// cannot be entered.
void scanRays(Piece* piece, Board* gameBoard, const int directions[][2], int count,
              Square** moves, int& moveCount) {
    Square* position = piece->getPos();
    if (position == nullptr || gameBoard == nullptr) return;

    Square** board = gameBoard->getBoard();
    const int x = position->getPosX();
    const int y = position->getPosY();

    for (int i = 0; i < count; ++i) {
        const int dx = directions[i][0];
        const int dy = directions[i][1];
        int nextX = x + dx;
        int nextY = y + dy;

        while (nextX >= 0 && nextX < 8 && nextY >= 0 && nextY < 8) {
            Square* destination = board[nextY * 8 + nextX];
            Piece* occupant = destination->getOccupant();

            if (occupant == nullptr) {
                moves[moveCount++] = destination;
            } else {
                if (occupant->getSide() != piece->getSide()) {
                    moves[moveCount++] = destination;
                }
                break;
            }

            nextX += dx;
            nextY += dy;
        }
    }
}
}

Piece::Piece(char pieceName, int value, int pieceSide, Square* startPos)
    : side{pieceSide}, pointVal{value}, isChecked{false}, hasMoved{false},
      name{pieceName}, currentPos{startPos}, legalMoves{nullptr} {}

Piece::~Piece() {
    delete[] legalMoves;
}

void Piece::clearLegalMoves() {
    delete[] legalMoves;
    // 64 board squares plus one nullptr terminator.
    legalMoves = new Square*[65]{};
}

void Piece::addLegalMove(Square* square) {
    if (square == nullptr) return;
    if (legalMoves == nullptr) clearLegalMoves();

    // Keep the list null-terminated and avoid duplicate destinations.
    int i = 0;
    while (i < 64 && legalMoves[i] != nullptr) {
        if (legalMoves[i] == square) return;
        ++i;
    }
    if (i < 64) legalMoves[i] = square;
}

void Piece::Move() {
    // The actual movement is handled by Player/GameMaster.
}

void Piece::setPos(Square* newPos) { currentPos = newPos; }
Square* Piece::getPos() const { return currentPos; }
bool Piece::getIsChecked() const { return isChecked; }
bool Piece::getHasMoved() const { return hasMoved; }
void Piece::setHasMoved(bool moved) { hasMoved = moved; }
int Piece::getSide() const { return side; }
Square** Piece::getLegalMoves() const { return legalMoves; }
int Piece::getValue() const { return pointVal; }

char Piece::getName() const {
    if (side == 0 && name >= 'a' && name <= 'z') {
        return static_cast<char>(name - 'a' + 'A');
    }
    return name;
}

Pawn::Pawn(int side, Square* startPos) : Piece('p', 1, side, startPos) {}

Piece* Pawn::clone(Square* newPos) const {
    Pawn* copy = new Pawn(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void Pawn::Scan(Board* gameBoard) {
    clearLegalMoves();
    if (currentPos == nullptr || gameBoard == nullptr) return;

    Square** board = gameBoard->getBoard();
    const int x = currentPos->getPosX();
    const int y = currentPos->getPosY();
    const int direction = (getSide() == 0) ? 1 : -1;
    const int nextY = y + direction;

    if (nextY < 0 || nextY >= 8) return;

    // A pawn moves straight only when the square in front is empty.
    Square* forward = board[nextY * 8 + x];
    if (forward->getOccupant() == nullptr) {
        addLegalMove(forward);

        // A pawn may move two squares only from its starting rank, and only
        // when both squares in front of it are empty.
        const int startingRank = (getSide() == 0) ? 1 : 6;
        if (!getHasMoved() && y == startingRank) {
            const int doubleY = y + 2 * direction;
            Square* doubleForward = board[doubleY * 8 + x];
            if (doubleForward->getOccupant() == nullptr) {
                addLegalMove(doubleForward);
            }
        }
    }

    // Pawns capture one square diagonally forward, never straight ahead.
    for (int dx : {-1, 1}) {
        const int captureX = x + dx;
        if (captureX < 0 || captureX >= 8) continue;

        Square* destination = board[nextY * 8 + captureX];
        Piece* occupant = destination->getOccupant();
        if (occupant != nullptr && occupant->getSide() != getSide()) {
            addLegalMove(destination);
        }
    }

    // En passant is available only immediately after an opposing pawn moves
    // two squares and finishes beside this pawn.
    if (gameBoard->getLastMoveWasPawn() &&
        gameBoard->getLastMoveSide() != getSide()) {
        const int lastFrom = gameBoard->getLastMoveFrom();
        const int lastTo = gameBoard->getLastMoveTo();
        if (lastFrom >= 0 && lastFrom < 64 && lastTo >= 0 && lastTo < 64) {
            const int lastFromY = lastFrom / 8;
            const int lastToX = lastTo % 8;
            const int lastToY = lastTo / 8;
            Piece* movedPawn = board[lastTo]->getOccupant();
            if (std::abs(lastToY - lastFromY) == 2 &&
                lastFrom % 8 == lastTo % 8 &&
                lastToY == y && std::abs(lastToX - x) == 1 &&
                movedPawn != nullptr && movedPawn->getSide() != getSide() &&
                (movedPawn->getName() == 'P' || movedPawn->getName() == 'p')) {
                Square* enPassantTarget = board[nextY * 8 + lastToX];
                if (enPassantTarget->getOccupant() == nullptr) {
                    addLegalMove(enPassantTarget);
                }
            }
        }
    }
}

void Pawn::EnPassant() {
    // The actual capture is performed by Player::DoMove, using Board's
    // recorded immediately preceding move.
}

King::King(int side, Square* startPos) : Piece('k', 100, side, startPos) {}

Piece* King::clone(Square* newPos) const {
    King* copy = new King(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void King::Scan(Board* gameBoard) {
    clearLegalMoves();
    if (currentPos == nullptr || gameBoard == nullptr) return;

    Square** board = gameBoard->getBoard();
    const int x = currentPos->getPosX();
    const int y = currentPos->getPosY();

    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) continue;
            const int nextX = x + dx;
            const int nextY = y + dy;
            if (nextX < 0 || nextX >= 8 || nextY < 0 || nextY >= 8) continue;
            Square* destination = board[nextY * 8 + nextX];
            Piece* occupant = destination->getOccupant();
            if (occupant == nullptr || occupant->getSide() != getSide()) {
                addLegalMove(destination);
            }
        }
    }

    // Castling: king and rook must be unmoved, the path must be empty, and
    // the king may not start in, cross, or finish in check.
    const int homeRank = (getSide() == 0) ? 0 : 7;
    if (!getHasMoved() && x == 4 && y == homeRank &&
        !gameBoard->isSquareAttacked(currentPos, 1 - getSide())) {
        // King-side castling (rook on h-file).
        Piece* kingRook = board[homeRank * 8 + 7]->getOccupant();
        if (kingRook != nullptr && kingRook->getSide() == getSide() &&
            (kingRook->getName() == 'R' || kingRook->getName() == 'r') &&
            !kingRook->getHasMoved() &&
            board[homeRank * 8 + 5]->getOccupant() == nullptr &&
            board[homeRank * 8 + 6]->getOccupant() == nullptr &&
            !gameBoard->isSquareAttacked(board[homeRank * 8 + 5], 1 - getSide()) &&
            !gameBoard->isSquareAttacked(board[homeRank * 8 + 6], 1 - getSide())) {
            addLegalMove(board[homeRank * 8 + 6]);
        }

        // Queen-side castling (rook on a-file). The b-file must be empty,
        // although the king does not pass through it.
        Piece* queenRook = board[homeRank * 8]->getOccupant();
        if (queenRook != nullptr && queenRook->getSide() == getSide() &&
            (queenRook->getName() == 'R' || queenRook->getName() == 'r') &&
            !queenRook->getHasMoved() &&
            board[homeRank * 8 + 1]->getOccupant() == nullptr &&
            board[homeRank * 8 + 2]->getOccupant() == nullptr &&
            board[homeRank * 8 + 3]->getOccupant() == nullptr &&
            !gameBoard->isSquareAttacked(board[homeRank * 8 + 3], 1 - getSide()) &&
            !gameBoard->isSquareAttacked(board[homeRank * 8 + 2], 1 - getSide())) {
            addLegalMove(board[homeRank * 8 + 2]);
        }
    }
}

void King::Castle() {
    // The king's two-square move is recognized and completed in Player::DoMove.
}

Queen::Queen(int side, Square* startPos) : Piece('q', 9, side, startPos) {}

Piece* Queen::clone(Square* newPos) const {
    Queen* copy = new Queen(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void Queen::Scan(Board* gameBoard) {
    clearLegalMoves();
    static const int directions[8][2] = {
        {0, 1}, {0, -1}, {1, 0}, {-1, 0},
        {1, 1}, {-1, 1}, {1, -1}, {-1, -1}
    };
    int moveCount = 0;
    scanRays(this, gameBoard, directions, 8, legalMoves, moveCount);
}

Rook::Rook(int side, Square* startPos) : Piece('r', 5, side, startPos) {}

Piece* Rook::clone(Square* newPos) const {
    Rook* copy = new Rook(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void Rook::Scan(Board* gameBoard) {
    clearLegalMoves();
    static const int directions[4][2] = {
        {0, 1}, {0, -1}, {1, 0}, {-1, 0}
    };
    int moveCount = 0;
    scanRays(this, gameBoard, directions, 4, legalMoves, moveCount);
}

void Rook::Castle() {
    // The rook's simultaneous movement is handled in Player::DoMove.
}

Knight::Knight(int side, Square* startPos) : Piece('n', 3, side, startPos) {}

Piece* Knight::clone(Square* newPos) const {
    Knight* copy = new Knight(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void Knight::Scan(Board* gameBoard) {
    clearLegalMoves();
    if (currentPos == nullptr || gameBoard == nullptr) return;

    static const int moves[8][2] = {
        {1, 2}, {2, 1}, {2, -1}, {1, -2},
        {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2}
    };
    Square** board = gameBoard->getBoard();
    const int x = currentPos->getPosX();
    const int y = currentPos->getPosY();

    for (const auto& move : moves) {
        const int nextX = x + move[0];
        const int nextY = y + move[1];
        if (nextX < 0 || nextX >= 8 || nextY < 0 || nextY >= 8) continue;

        Square* destination = board[nextY * 8 + nextX];
        Piece* occupant = destination->getOccupant();
        if (occupant == nullptr || occupant->getSide() != getSide()) {
            addLegalMove(destination);
        }
    }
}

Bishop::Bishop(int side, Square* startPos) : Piece('b', 3, side, startPos) {}

Piece* Bishop::clone(Square* newPos) const {
    Bishop* copy = new Bishop(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void Bishop::Scan(Board* gameBoard) {
    clearLegalMoves();
    static const int directions[4][2] = {
        {1, 1}, {-1, 1}, {1, -1}, {-1, -1}
    };
    int moveCount = 0;
    scanRays(this, gameBoard, directions, 4, legalMoves, moveCount);
}

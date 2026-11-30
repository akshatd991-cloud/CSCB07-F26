#include "Piece.h"
#include "Square.h"
#include "Board.h"

Piece::Piece(char name, int value, int side, Square* startPos): 
    side{side},pointVal{value},isChecked{false},hasMoved{false},
    name{name},currentPos{startPos},legalMoves{nullptr}{}

Piece::~Piece(){
    delete[] legalMoves;
}

void Piece::Move(){
    // The actual movement will be handled by GameMaster.
}

void Piece::setPos(Square* newPos){
    currentPos = newPos;
}

Square *Piece::getPos() const{
    return currentPos;
}

bool Piece::getIsChecked() const{
    return isChecked;
}

bool Piece::getHasMoved() const{
    return hasMoved;
}

void Piece::setHasMoved(bool moved){
    hasMoved = moved;
}

char Piece::getName() const{
    if (side == 0) return (name - 32); //It should put the character in upprercase
    return name;
}

int Piece::getSide() const{
    return side;
}

Square** Piece::getLegalMoves() const{
    return legalMoves;
}

int Piece::getValue() const{
    return pointVal;
}

Pawn::Pawn(int side, Square* startPos) : Piece('p', 1, side, startPos) {}

Piece* Pawn::clone(Square* newPos) const{
    Pawn* copy = new Pawn(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void Pawn::Scan(Board* gameBoard){
    delete[] legalMoves;// Delete the old legalMoves array.
    
    legalMoves = new Square*[5]{};
    if (currentPos == nullptr || gameBoard == nullptr) return;
    
    Square** board = gameBoard->getBoard();

    int x = currentPos->getPosX();
    int y = currentPos->getPosY();

    int direction;

    if (getSide() == 0){
        direction = 1; // White moves up
    } else {
        direction = -1; // Black moves down
    }
    int moveCount = 0;
    
    // Move forward one square
    int nextY = y + direction;
    if (nextY >= 0 && nextY < 8){
        Square* forward = board[nextY * 8 + x];
        if (forward->getOccupant() == nullptr){
            legalMoves[moveCount] = forward;
            moveCount++;

            // Move forward two squares
            int startingRank;
            if (getSide() == 0){
                startingRank = 1;
            } else {
                startingRank = 6;
            }
            if (y == startingRank){
                int doubleY = y + direction * 2;
                Square* doubleForward = board[doubleY * 8 + x];
                if (doubleForward->getOccupant() == nullptr){
                    legalMoves[moveCount] = doubleForward;
                    moveCount++;
                }
            }
        }
        //  Capture diagonally left/right
        for (int dx = -1; dx <= 1; dx += 2){
            int captureX = x + dx;
            if (captureX >= 0 && captureX < 8){
                Square* destination = board[nextY * 8 + captureX];
                Piece* occupant = destination->getOccupant();
                if (occupant != nullptr){
                    if (occupant->getSide() != getSide()){
                        legalMoves[moveCount] = destination;
                        moveCount++;
                    }
                }
            }
        }
    }
}
    

void Pawn::EnPassant(){

}

King::King(int side, Square* startPos): Piece('k', 100, side, startPos) {}

Piece* King::clone(Square* newPos) const{
    King* copy = new King(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void King::Scan(Board* gameBoard){

    delete[] legalMoves;
    legalMoves = new Square*[9]{};

    if (currentPos == nullptr || gameBoard == nullptr) return;

    Square** board = gameBoard->getBoard();
    int x = currentPos->getPosX();
    int y = currentPos->getPosY();
    int moveCount = 0;
    // Check the eight squares around the King.
    for (int dx = -1; dx <= 1; dx++){
        for (int dy = -1; dy <= 1; dy++){
            // The King cannot move to its current square.
            if (dx == 0 && dy == 0) continue;
            int nextX = x + dx;
            int nextY = y + dy;
            // Check board boundaries.
            if (nextX >= 0 && nextX < 8 && nextY >= 0 && nextY < 8){
                Square* destination = board[nextY * 8 + nextX];
                Piece* occupant = destination->getOccupant();
                // Empty square.
                if (occupant == nullptr){
                    legalMoves[moveCount] = destination;
                    moveCount++;
                }

                // Enemy piece.
                else if (occupant->getSide() != getSide()){
                    legalMoves[moveCount] = destination;
                    moveCount++;
                }
            }
        }
    }

    // TODO:
    // GameMaster needs to check whether these squares are attacked.
}
void King::Castle(){
    // TODO: Implement castling later.
}



Queen::Queen(int side, Square* startPos) : Piece('q', 9, side, startPos) {}

Piece* Queen::clone(Square* newPos) const{
    Queen* copy = new Queen(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void Queen::Scan(Board* gameBoard){
    delete[] legalMoves;
    
    legalMoves = new Square*[65]{};
    if (currentPos == nullptr || gameBoard == nullptr) return;

    Square** board = gameBoard->getBoard();
    int x = currentPos->getPosX();
    int y = currentPos->getPosY();
    int moveCount = 0;
    // Queen moves in 8 directions.
    int directions[8][2] = {
        { 0,  1}, // Up
        { 0, -1}, // Down
        { 1,  0}, // Right
        {-1,  0}, // Left
        { 1,  1}, // Up-right
        {-1,  1}, // Up-left
        { 1, -1}, // Down-right
        {-1, -1}  // Down-left
    };
    // Check each direction.
    for (int i = 0; i < 8; i++){
        int dx = directions[i][0];
        int dy = directions[i][1];
        int nextX = x + dx;
        int nextY = y + dy;
        // Continue moving in this direction.
        while (nextX >= 0 && nextX < 8 && nextY >= 0 && nextY < 8){
            Square* destination = board[nextY * 8 + nextX];
            Piece* occupant = destination->getOccupant();
            // Empty square: add and continue.
            if (occupant == nullptr){
                legalMoves[moveCount] = destination;
                moveCount++;
            }
            // Enemy piece: add, then stop.
            else if (occupant->getSide() != getSide()){
                legalMoves[moveCount] = destination;
                moveCount++;
                break;
            }
            // Friendly piece: stop without adding.
            else{
                break;
            }
            // Move one square further in this direction.
            nextX += dx;
            nextY += dy;
        }
    }
}




Rook::Rook(int side, Square* startPos) : Piece('r', 5, side, startPos) {}

Piece* Rook::clone(Square* newPos) const{
    Rook* copy = new Rook(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void Rook::Scan(Board* gameBoard){
    delete[] legalMoves;
    
    legalMoves = new Square*[65]{};
    if (currentPos == nullptr || gameBoard == nullptr) return;
    
    Square** board = gameBoard->getBoard();
    int x = currentPos->getPosX();
    int y = currentPos->getPosY();
    int moveCount = 0;
    // Rook moves horizontally and vertically.
    int directions[4][2] = {
        { 0,  1}, // Up
        { 0, -1}, // Down
        { 1,  0}, // Right
        {-1,  0}  // Left
    };
    // Check each direction.
    for (int i = 0; i < 4; i++){
        int dx = directions[i][0];
        int dy = directions[i][1];
        int nextX = x + dx;
        int nextY = y + dy;
        
        while (nextX >= 0 && nextX < 8 && nextY >= 0 && nextY < 8){
            Square* destination = board[nextY * 8 + nextX];
            Piece* occupant = destination->getOccupant();
            // Empty square.
            if (occupant == nullptr){
                legalMoves[moveCount] = destination;
                moveCount++;
            }
            // Enemy piece.
            else if (occupant->getSide() != getSide()){
                legalMoves[moveCount] = destination;
                moveCount++;
                break;
            }
            // Friendly piece.
            else{
                break;
            }
            nextX += dx;
            nextY += dy;
        }
    }
}

void Rook::Castle(){
    // TODO: Implement castling later.
}


Knight::Knight(int side, Square* startPos) : Piece('n', 3, side, startPos) {}

Piece* Knight::clone(Square* newPos) const{
    Knight* copy = new Knight(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void Knight::Scan(Board* gameBoard){
    delete[] legalMoves;
    legalMoves = new Square*[9]{};

    if (currentPos == nullptr || gameBoard == nullptr) return;
    Square** board = gameBoard->getBoard();

    int x = currentPos->getPosX();
    int y = currentPos->getPosY();
    int moveCount = 0;
    // The Knight has 8 possible L-shaped moves.
    int moves[8][2] = {
        { 1,  2},
        { 2,  1},
        { 2, -1},
        { 1, -2},
        {-1, -2},
        {-2, -1},
        {-2,  1},
        {-1,  2}
    };
    for (int i = 0; i < 8; i++){
        int nextX = x + moves[i][0];
        int nextY = y + moves[i][1];
        // Check board boundaries.
        if (nextX >= 0 && nextX < 8 &&
            nextY >= 0 && nextY < 8){
            Square* destination = board[nextY * 8 + nextX];
            Piece* occupant = destination->getOccupant();
            // Empty square.
            if (occupant == nullptr){
                legalMoves[moveCount] = destination;
                moveCount++;
            }
            // Enemy piece.
            else if (occupant->getSide() != getSide()){

                legalMoves[moveCount] = destination;
                moveCount++;
            }
        }
    }
}


Bishop::Bishop(int side, Square* startPos) : Piece('b', 3, side, startPos) {}

Piece* Bishop::clone(Square* newPos) const{
    Bishop* copy = new Bishop(getSide(), newPos);
    copy->setHasMoved(getHasMoved());
    return copy;
}

void Bishop::Scan(Board* gameBoard){
    delete[] legalMoves;
    legalMoves = new Square*[65]{};

    if (currentPos == nullptr || gameBoard == nullptr) return;
    Square** board = gameBoard->getBoard();

    int x = currentPos->getPosX();
    int y = currentPos->getPosY();
    int moveCount = 0;
    // Bishop moves diagonally.
    int directions[4][2] = {
        { 1,  1}, // Up-right
        {-1,  1}, // Up-left
        { 1, -1}, // Down-right
        {-1, -1}  // Down-left
    };
    // Check each direction.
    for (int i = 0; i < 4; i++){
        int dx = directions[i][0];
        int dy = directions[i][1];
        int nextX = x + dx;
        int nextY = y + dy;
        while (nextX >= 0 && nextX < 8 && nextY >= 0 && nextY < 8){
            Square* destination = board[nextY * 8 + nextX];
            Piece* occupant = destination->getOccupant();
            // Empty square.
            if (occupant == nullptr){
                legalMoves[moveCount] = destination;
                moveCount++;
            }
            // Enemy piece.
            else if (occupant->getSide() != getSide()){
                legalMoves[moveCount] = destination;
                moveCount++;
                break;
            }
            // Friendly piece.
            else{
                break;
            }
            nextX += dx;
            nextY += dy;
        }
    }
}

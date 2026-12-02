
#include "GameMaster.h"
#include <iostream>
#include <typeinfo>
#include <string>
#include <cctype>
#include <sstream>

#include "HumanPlayer.h"
#include "ComPlayer.h"

using namespace std;

GameMaster::GameMaster():
    gameBoard{new Board},
    isPlaying{false},
    turn{0},
    player1{nullptr},
    player2{nullptr},
    bot1{nullptr},
    bot2{nullptr}
{}

GameMaster::~GameMaster(){
    delete player1;
    delete player2;
    delete gameBoard;
}

// Find the king of the specified side.
Piece *GameMaster::findKing(Board *board, int side){
    if (board == nullptr) return nullptr;

    Square* kingSquare = board->findKing(side);

    if (kingSquare == nullptr){
        return nullptr;
    }

    return kingSquare->getOccupant();
}

// Display the current board.
void GameMaster::drawBoard(){
    cout << gameBoard << endl;
}

// Check whether the specified player has at least one legal move.
bool GameMaster::hasLegal(Board *board, Player *player, int side){
    if (board == nullptr || player == nullptr){
        return false;
    }

    for (int i = 0; i < 64; ++i){
        Piece *piece = board->getBoard()[i]->getOccupant();

        if (piece == nullptr || piece->getSide() != side){
            continue;
        }

        piece->Scan(board);

        Square **moves = piece->getLegalMoves();

        if (moves == nullptr){
            continue;
        }

        for (int j = 0; moves[j] != nullptr; ++j){
            int endIndex = moves[j]->getCoordinates();

            // Simulate the move on a copied board.
            Board temp(*board);

            Piece *captured = player->DoMove(i, endIndex, &temp);

            delete captured;

            // A legal move cannot leave our own king in check.
            if (!temp.isInCheck(side)){
                return true;
            }
        }
    }

    return false;
}

// Check checkmate or stalemate.
bool GameMaster::checkMate(Board *board, Player *next, int nextSide){
    if (board == nullptr || next == nullptr){
        return false;
    }

    bool inCheck = board->isInCheck(nextSide);

    string winner = (nextSide == 0) ? "Black" : "White";

    if (!hasLegal(board, next, nextSide)){
        if (inCheck){
            cout << "Checkmate! " << winner << " wins!" << endl;
        }
        else{
            cout << "Stalemate!" << endl;
        }

        return true;
    }

    return false;
}

// Start a new game.
void GameMaster::startGame(string p1, string p2){

    // End the previous game if necessary.
    if (player1 != nullptr || player2 != nullptr){
        endGame();
    }

    gameBoard->setupBoard();

    turn = 0;
    bot1 = nullptr;
    bot2 = nullptr;

    // Create player 1.
    if (p1 == "human"){
        player1 = new HumanPlayer(0, gameBoard);
    }
    else{
        int botDiff = (p1.size() > 8) ? p1[8] - '0' : 1;

        bot1 = new ComputerPlayer(botDiff, 0, gameBoard);
        player1 = bot1;
    }

    // Create player 2.
    if (p2 == "human"){
        player2 = new HumanPlayer(1, gameBoard);
    }
    else{
        int botDiff = (p2.size() > 8) ? p2[8] - '0' : 1;

        bot2 = new ComputerPlayer(botDiff, 1, gameBoard);
        player2 = bot2;
    }

    isPlaying = true;
}

// End the current game.
void GameMaster::endGame(){
    isPlaying = false;
    turn = 0;

    delete player1;
    player1 = nullptr;

    delete player2;
    player2 = nullptr;

    bot1 = nullptr;
    bot2 = nullptr;

    delete gameBoard;
    gameBoard = new Board;
}

// Promote a pawn when it reaches the last rank.
void GameMaster::promotePawn(int endIndex, int side, char promotion){

    Square* square = gameBoard->getBoard()[endIndex];

    Piece* pawn = square->getOccupant();

    if (pawn == nullptr){
        return;
    }

    if ((pawn->getName() != 'P' && pawn->getName() != 'p') ||
        pawn->getSide() != side){
        return;
    }

    int lastRank = (side == 0) ? 7 : 0;

    if (square->getPosY() != lastRank){
        return;
    }

    // Convert the promotion choice to lowercase.
    char choice = static_cast<char>(
        tolower(static_cast<unsigned char>(promotion))
    );

    // Invalid choices default to queen.
    if (choice != 'q' && choice != 'r' &&
        choice != 'b' && choice != 'n'){
        choice = 'q';
    }

    delete pawn;

    Piece* promoted = nullptr;

    switch (choice){
        case 'r':
            promoted = new Rook(side, square);
            break;

        case 'b':
            promoted = new Bishop(side, square);
            break;

        case 'n':
            promoted = new Knight(side, square);
            break;

        default:
            promoted = new Queen(side, square);
            break;
    }

    promoted->setHasMoved(true);

    square->setOccupant(promoted);
}

// Validate and execute a move.
bool GameMaster::executeMove(
    int startIndex,
    int endIndex,
    int side,
    char promotion
){

    if (gameBoard == nullptr ||
        startIndex < 0 || startIndex >= 64 ||
        endIndex < 0 || endIndex >= 64 ||
        startIndex == endIndex){
        return false;
    }

    Square* start = gameBoard->getBoard()[startIndex];
    Square* end = gameBoard->getBoard()[endIndex];

    Piece* piece = start->getOccupant();

    if (piece == nullptr || piece->getSide() != side){
        return false;
    }

    // Check whether the destination is a legal move.
    piece->Scan(gameBoard);

    bool destinationIsLegal = false;

    Square** moves = piece->getLegalMoves();

    if (moves != nullptr){
        for (int i = 0; moves[i] != nullptr; ++i){
            if (moves[i] == end){
                destinationIsLegal = true;
                break;
            }
        }
    }

    if (!destinationIsLegal){
        return false;
    }

    Player* mover = (side == 0) ? player1 : player2;
    Player* opponent = (side == 0) ? player2 : player1;

    if (mover == nullptr || opponent == nullptr){
        return false;
    }

    // First simulate the move on a copied board.
    // DoMove handles normal moves, en passant and castling.
    Board temp(*gameBoard);

    Piece* tempCaptured = mover->DoMove(
        startIndex,
        endIndex,
        &temp
    );

    delete tempCaptured;

    // Reject the move if our own king would be in check.
    if (temp.isInCheck(side)){
        return false;
    }

    // Execute the actual move.
    Piece* captured = mover->DoMove(
        startIndex,
        endIndex,
        gameBoard
    );

    // Remove a captured piece from the opponent's piece list.
    if (captured != nullptr){
        opponent->getRidOfPiece(*captured);
        delete captured;
    }

    // Check whether the pawn needs promotion.
    promotePawn(endIndex, side, promotion);

    return true;
}

// Process the next turn.
void GameMaster::nextMove(){

    if (!isPlaying || player1 == nullptr || player2 == nullptr){
        return;
    }

    const int side = turn % 2;

    Player* currentPlayer = (side == 0) ? player1 : player2;
    Player* nextPlayer = (side == 0) ? player2 : player1;

    string startSquare;
    string endSquare;

    char promotion = 'q';

    int startIndex = -1;
    int endIndex = -1;

    // Human player's turn.
    if (typeid(*currentPlayer) == typeid(HumanPlayer)){

        if (!(cin >> startSquare >> endSquare)){
            return;
        }

        // Read an optional promotion choice.
        // Example: a7 a8 n
        string remainder;
        getline(cin, remainder);

        istringstream extra(remainder);

        char requested = 'q';

        if (extra >> requested){
            promotion = requested;
        }

        // Validate the coordinate format.
        if (startSquare.size() != 2 ||
            endSquare.size() != 2){
            return;
        }

        if (startSquare[0] < 'a' || startSquare[0] > 'h' ||
            endSquare[0] < 'a' || endSquare[0] > 'h' ||
            startSquare[1] < '1' || startSquare[1] > '8' ||
            endSquare[1] < '1' || endSquare[1] > '8'){
            return;
        }

        // Convert chess coordinates to board indices.
        startIndex =
            (startSquare[1] - '1') * 8 +
            (startSquare[0] - 'a');

        endIndex =
            (endSquare[1] - '1') * 8 +
            (endSquare[0] - 'a');
    }

    // Computer player's turn.
    else{

        ComputerPlayer* bot = (side == 0) ? bot1 : bot2;

        if (bot == nullptr){
            return;
        }

        Move botMove = bot->getMove(gameBoard, side);

        if (botMove.start == nullptr || botMove.end == nullptr){
            return;
        }

        startIndex = botMove.start->getCoordinates();
        endIndex = botMove.end->getCoordinates();

        // Computer promotion defaults to a queen.
        promotion = 'q';
    }

    // Execute the move.
    if (!executeMove(startIndex, endIndex, side, promotion)){
        return;
    }

    // Switch turns.
    ++turn;

    drawBoard();

    // Check whether the opponent is checkmated or stalemated.
    if (checkMate(gameBoard, nextPlayer, 1 - side)){
        endGame();
    }
}

// Return whether the game is currently running.
bool GameMaster::getIsPlaying(){
    return isPlaying;
}

// Resign the current game.
void GameMaster::Resign(){

    if ((turn % 2) == 0){
        cout << "Black wins!" << endl;
    }
    else{
        cout << "White wins!" << endl;
    }

    endGame();
}

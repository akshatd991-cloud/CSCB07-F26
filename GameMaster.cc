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
    gameBoard{new Board}, isPlaying{false}, turn{0},
    player1{nullptr}, player2{nullptr}, bot1{nullptr}, bot2{nullptr},
    whiteScore{0.0}, blackScore{0.0}, finishByCheckmate{false}, customSetup{false} {}

GameMaster::~GameMaster(){
    delete player1;
    delete player2;
    delete gameBoard;
}

Piece *GameMaster::findKing(Board *board, int side){
    if (board == nullptr) return nullptr;
    Square* kingSquare = board->findKing(side);
    return kingSquare == nullptr ? nullptr : kingSquare->getOccupant();
}

void GameMaster::drawBoard(){
    if (gameBoard != nullptr) cout << *gameBoard << endl;
}

bool GameMaster::hasLegal(Board *board, Player *player, int side){
    if (board == nullptr || player == nullptr) return false;
    for (int i = 0; i < 64; ++i){
        Piece *piece = board->getBoard()[i]->getOccupant();
        if (piece == nullptr || piece->getSide() != side) continue;

        piece->Scan(board);
        Square **moves = piece->getLegalMoves();
        if (moves == nullptr) continue;

        for (int j = 0; moves[j] != nullptr; ++j){
            const int endIndex = moves[j]->getCoordinates();
            Board temp(*board);
            Piece *captured = player->DoMove(i, endIndex, &temp);
            delete captured;
            if (!temp.isInCheck(side)) return true;
        }
    }
    return false;
}

bool GameMaster::checkMate(Board *board, Player *next, int nextSide){
    if (board == nullptr || next == nullptr) return false;
    const bool inCheck = board->isInCheck(nextSide);
    if (!hasLegal(board, next, nextSide)) {
        if (inCheck) {
            const string winner = (nextSide == 0) ? "Black" : "White";
            cout << "Checkmate! " << winner << " wins!" << endl;
            if (nextSide == 0) blackScore += 1.0;
            else whiteScore += 1.0;
        } else {
            cout << "Stalemate!" << endl;
            whiteScore += 0.5;
            blackScore += 0.5;
        }
        return true;
    }
    return false;
}

void GameMaster::startGame(string p1, string p2){
    auto validPlayer = [](const string& value) {
        return value == "human" || value == "computer1" || value == "computer2" ||
               value == "computer3" || value == "computer4";
    };
    if (!validPlayer(p1) || !validPlayer(p2)) {
        cout << "Invalid player type. Use human or computer1-4." << endl;
        return;
    }
    if (player1 != nullptr || player2 != nullptr) endGame();
    if (!customSetup) gameBoard->setupBoard();
    customSetup = false;
    // Preserve the side selected in setup mode.
    if (turn < 0 || turn > 1) turn = 0;
    bot1 = nullptr;
    bot2 = nullptr;

    if (p1 == "human") player1 = new HumanPlayer(0, gameBoard);
    else {
        int botDiff = (p1.size() > 8) ? p1[8] - '0' : 1;
        bot1 = new ComputerPlayer(botDiff, 0, gameBoard);
        player1 = bot1;
    }

    if (p2 == "human") player2 = new HumanPlayer(1, gameBoard);
    else {
        int botDiff = (p2.size() > 8) ? p2[8] - '0' : 1;
        bot2 = new ComputerPlayer(botDiff, 1, gameBoard);
        player2 = bot2;
    }
    isPlaying = true;
}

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
    customSetup = false;
}

void GameMaster::promotePawn(int endIndex, int side, char promotion){
    Square* square = gameBoard->getBoard()[endIndex];
    Piece* pawn = square->getOccupant();
    if (pawn == nullptr || (pawn->getName() != 'P' && pawn->getName() != 'p')) return;
    const int lastRank = (side == 0) ? 7 : 0;
    if (square->getPosY() != lastRank) return;

    char choice = static_cast<char>(tolower(static_cast<unsigned char>(promotion)));
    if (choice != 'q' && choice != 'r' && choice != 'b' && choice != 'n') choice = 'q';
    delete pawn;

    Piece* promoted = nullptr;
    switch (choice){
        case 'r': promoted = new Rook(side, square); break;
        case 'b': promoted = new Bishop(side, square); break;
        case 'n': promoted = new Knight(side, square); break;
        default: promoted = new Queen(side, square); break;
    }
    promoted->setHasMoved(true);
    square->setOccupant(promoted);
}

bool GameMaster::executeMove(int startIndex, int endIndex, int side, char promotion){
    if (gameBoard == nullptr || startIndex < 0 || startIndex >= 64 ||
        endIndex < 0 || endIndex >= 64 || startIndex == endIndex) return false;

    Square* start = gameBoard->getBoard()[startIndex];
    Square* end = gameBoard->getBoard()[endIndex];
    Piece* piece = start->getOccupant();
    if (piece == nullptr || piece->getSide() != side) return false;

    piece->Scan(gameBoard);
    bool destinationIsLegal = false;
    Square** moves = piece->getLegalMoves();
    if (moves != nullptr){
        for (int i = 0; moves[i] != nullptr; ++i){
            if (moves[i] == end){ destinationIsLegal = true; break; }
        }
    }
    if (!destinationIsLegal) return false;

    Player* mover = (side == 0) ? player1 : player2;
    Player* opponent = (side == 0) ? player2 : player1;

    // Simulate first. This also simulates en passant and castling because
    // those actions are implemented in Player::DoMove.
    Board temp(*gameBoard);
    Piece* tempCaptured = mover->DoMove(startIndex, endIndex, &temp);
    delete tempCaptured;
    if (temp.isInCheck(side)) return false;

    Piece* captured = mover->DoMove(startIndex, endIndex, gameBoard);
    if (captured != nullptr){
        opponent->getRidOfPiece(*captured);
        delete captured;
    }
    promotePawn(endIndex, side, promotion);
    return true;
}

void GameMaster::nextMove(){
    if (!isPlaying || player1 == nullptr || player2 == nullptr) return;

    const int side = turn % 2;
    Player* currentPlayer = (side == 0) ? player1 : player2;
    Player* nextPlayer = (side == 0) ? player2 : player1;
    string startSquare, endSquare;
    char promotion = 'q';
    int startIndex = -1;
    int endIndex = -1;

    bool isOnlyKing = true;
    for(int k = 0; k<64; k++)
    {   


        Piece *remaining = gameBoard->getBoard()[k]->getOccupant();
        if(remaining != nullptr)
        {
            if(remaining->getName() != 'k' && remaining->getName() != 'K')
            {
                    isOnlyKing = false;
                    break;
            }
        }

    }
    if(isOnlyKing)
    {
        cout << "Stalemate!" << endl;
        blackPoints += 0.5;
        whitePoints += 0.5;
        endGame();
        return;

    }

    if (typeid(*currentPlayer) == typeid(HumanPlayer)){
        if (!(cin >> startSquare >> endSquare)) return;
        string remainder;
        getline(cin, remainder);
        istringstream extra(remainder);
        char requested = 'q';
        if (extra >> requested) promotion = requested;

        if (startSquare.size() != 2 || endSquare.size() != 2 ||
            startSquare[0] < 'a' || startSquare[0] > 'h' ||
            endSquare[0] < 'a' || endSquare[0] > 'h' ||
            startSquare[1] < '1' || startSquare[1] > '8' ||
            endSquare[1] < '1' || endSquare[1] > '8') {
            cout << "Invalid coordinates. Use files a-h and ranks 1-8." << endl;
            return;
        }

        startIndex = (startSquare[1] - '1') * 8 + (startSquare[0] - 'a');
        endIndex = (endSquare[1] - '1') * 8 + (endSquare[0] - 'a');
    } else {
        ComputerPlayer* bot = (side == 0) ? bot1 : bot2;
        if (bot == nullptr) return;
        Move botMove = bot->getMove(gameBoard, side);
        if (botMove.start == nullptr || botMove.end == nullptr) return;
        startIndex = botMove.start->getCoordinates();
        endIndex = botMove.end->getCoordinates();
        // Computer promotion defaults to a queen.
    }

    if (!executeMove(startIndex, endIndex, side, promotion)) {
        cout << "Illegal move. Please try again." << endl;
        return;
    }

    ++turn;
    drawBoard();
    if (gameBoard->isInCheck(0)) cout << "White is in check." << endl;
    if (gameBoard->isInCheck(1)) cout << "Black is in check." << endl;
    if (checkMate(gameBoard, nextPlayer, 1 - side)) endGame();
}

bool GameMaster::getIsPlaying(){
    return isPlaying;
}

void GameMaster::Resign(){
    if (!isPlaying) {
        cout << "No game is currently running." << endl;
        return;
    }
    if ((turn % 2) == 0) {
        cout << "Black wins!" << endl;
        blackScore += 1.0;
    } else {
        cout << "White wins!" << endl;
        whiteScore += 1.0;
    }
    endGame();
}

bool GameMaster::setupPlace(char pieceName, const string& coordinate){
    if (isPlaying || coordinate.size() != 2 || coordinate[0] < 'a' || coordinate[0] > 'h' ||
        coordinate[1] < '1' || coordinate[1] > '8') return false;
    int x = coordinate[0] - 'a';
    int y = coordinate[1] - '1';
    int index = y * 8 + x;
    int side = (pieceName >= 'A' && pieceName <= 'Z') ? 0 : 1;
    char kind = static_cast<char>(tolower(static_cast<unsigned char>(pieceName)));
    Piece* replacement = nullptr;
    switch (kind) {
        case 'k': replacement = new King(side, gameBoard->getBoard()[index]); break;
        case 'q': replacement = new Queen(side, gameBoard->getBoard()[index]); break;
        case 'r': replacement = new Rook(side, gameBoard->getBoard()[index]); break;
        case 'b': replacement = new Bishop(side, gameBoard->getBoard()[index]); break;
        case 'n': replacement = new Knight(side, gameBoard->getBoard()[index]); break;
        case 'p':
            if (y == 0 || y == 7) return false;
            replacement = new Pawn(side, gameBoard->getBoard()[index]); break;
        default: return false;
    }
    Piece* old = gameBoard->getBoard()[index]->getOccupant();
    delete old;
    gameBoard->getBoard()[index]->setOccupant(replacement);
    drawBoard();
    return true;
}

bool GameMaster::setupRemove(const string& coordinate){
    if (isPlaying || coordinate.size() != 2 || coordinate[0] < 'a' || coordinate[0] > 'h' ||
        coordinate[1] < '1' || coordinate[1] > '8') return false;
    int index = (coordinate[1] - '1') * 8 + (coordinate[0] - 'a');
    Piece* old = gameBoard->getBoard()[index]->getOccupant();
    delete old;
    gameBoard->getBoard()[index]->setOccupant(nullptr);
    drawBoard();
    return true;
}

bool GameMaster::setupSetTurn(const string& colour){
    if (isPlaying) return false;
    if (colour == "white") turn = 0;
    else if (colour == "black") turn = 1;
    else return false;
    return true;
}

bool GameMaster::setupValid() const{
    int whiteKings = 0, blackKings = 0;
    for (int i = 0; i < 64; ++i) {
        Piece* piece = gameBoard->getBoard()[i]->getOccupant();
        if (piece == nullptr) continue;
        char name = piece->getName();
        if (name == 'K') ++whiteKings;
        if (name == 'k') ++blackKings;
        if ((name == 'P' || name == 'p') &&
            (gameBoard->getBoard()[i]->getPosY() == 0 || gameBoard->getBoard()[i]->getPosY() == 7)) return false;
    }
    return whiteKings == 1 && blackKings == 1 && !gameBoard->isInCheck(0) && !gameBoard->isInCheck(1);
}

void GameMaster::printScore() const{
    cout << "Final Score:" << endl;
    cout << "White: " << whiteScore << endl;
    cout << "Black: " << blackScore << endl;
}

bool GameMaster::isInSetup() const { return !isPlaying; }
void GameMaster::finishSetup() { customSetup = true; }
bool GameMaster::isCurrentTurnHuman() const {
    Player* current = (turn % 2 == 0) ? player1 : player2;
    return current != nullptr && typeid(*current) == typeid(HumanPlayer);
}

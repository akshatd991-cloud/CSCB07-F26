#include "GameMaster.h"
#include <iostream>
#include <typeinfo>
#include <string>
#include "HumanPlayer.h"
#include "ComPlayer.h"
#include <utility>
using namespace std;

GameMaster::GameMaster(): 
    gameBoard{new Board}, isPlaying{false}, turn{0}, player1{nullptr}, player2{nullptr}, bot1{nullptr}, bot2{nullptr}, whitePoints{0}, blackPoints{0}{}

GameMaster::~GameMaster(){
    delete player1;
    delete player2;
    delete gameBoard;   
}

Piece *GameMaster::findKing(Board *board, int side)
{
    for (int i = 0; i < 64; i++)
    {
        Piece *piece = board->getBoard()[i]->getOccupant();
        if (piece != nullptr && piece->getSide() == side && (piece->getName() == 'k' || piece->getName() == 'K'))
        {
            return piece;
        }
    }
    return nullptr;
}



void GameMaster::drawBoard(){
    cout << gameBoard << endl;
}
bool GameMaster::hasLegal(Board *board, Player *player, int side)
{
    for (int i = 0; i < 64; i++)
    {
        Piece *piece = board->getBoard()[i]->getOccupant();
        if (piece == nullptr)
        {
            continue;
        }
        if (piece->getSide() == side)
        {
            piece->Scan(board);
            Square **moves = piece->getLegalMoves();
            if(moves != nullptr)
            {
                for(int j = 0; moves[j] != nullptr; j++)
                {
                    Board *temp = new Board(*board);
                    Piece *tempDisplaced = player->DoMove(i, moves[j]->getCoordinates(), temp);
                    delete tempDisplaced;
                    player->scanForCheck(findKing(temp, side), temp);
                    bool noEscape = player->getIsChecked();
                    delete temp;
                    if (noEscape == false) 
                    {
                        
                        return true;
                    }
                }
            }
            
        }
    }
    return false;
}


bool GameMaster::checkMate(Board *board, Player *next, int nextSide){
    bool inCheck = next->scanForCheck(findKing(board, nextSide), board);
    
    string moverName = (nextSide == 0) ? "Black" : "White";
    if (hasLegal(board, next, nextSide) == false)
    {
        if (inCheck){
            cout << "Checkmate! " << moverName << " wins!" << endl;
        } else {
            cout << "Stalemate!" << endl;
            blackPoints += 0.5;
            whitePoints += 0.5;
        }
        return true;
    }
    return false;
}



void GameMaster::startGame(std::string p1, std::string p2){
    gameBoard->setupBoard();
    if (p1 == "human"){
        player1 = new HumanPlayer(0, gameBoard);
    } else { //if the player is not "human" then it is "computer[x]", where x is a single digit for the difficulty
        int botDiff = p1[8] - '0'; //converts the digit char into an int
        bot1 = new ComputerPlayer(botDiff, 0, gameBoard);
        player1 = bot1;
        
    }

    if (p2 == "human"){
        player2 = new HumanPlayer(1, gameBoard);
    } else {
        int botDiff = p2[8] - '0';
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
    player2 =nullptr;

    delete gameBoard;
    gameBoard = new Board;
}

void GameMaster::nextMove(){
    if (!isPlaying || player1 == nullptr || player2 == nullptr){
        return;
    }
    
    string startSquare, endSquare;
    string letters = "abcdefgh";
    string numbers = "12345678";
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
    if (turn%2 == 0){
        //Player 1 turn
        if (typeid(*player1) == typeid(HumanPlayer)){
            //Player 1 is human
            cin >> startSquare;
            cin >> endSquare;

            if (startSquare.length() != 2 || endSquare.length() != 2){
                //Wrong inputs for length
                return;
            } else if (letters.find(startSquare[0]) == string::npos || letters.find(endSquare[0]) == string::npos){
                //Wrong format for letters
                return;
            } else if (numbers.find(startSquare[1]) == string::npos || numbers.find(endSquare[1]) == string::npos){
                //Wrong format for number
                return;
            } else {
                //The inputs are correct, process the move

                //TODO, convert the input from "a1" to "0"           
                int startX = startSquare[0] - 'a';
                int startY = startSquare[1] - '1';
                int endX = endSquare[0] - 'a';
                int endY = endSquare[1] - '1';// Convert coordinates
                
                int startIndex = 8 * startY + startX;
                int endIndex = 8 * endY + endX;// Convert coordinates to board indices

                //TODO, check if there is a piece on the start square
                Square* start = gameBoard->getBoard()[startIndex];
                Square* end = gameBoard->getBoard()[endIndex];
                
                Piece* piece = start->getOccupant();
                if (piece == nullptr){
                    return;
                }

                //TODO, check the side of the piece
                if (piece->getSide() != turn%2){ //0 is white, 1 is black
                    return;
                }
                //Create Temporary Board
                Board *temp = new Board(*gameBoard);
               
                //TODO, check if the destination is a valid move (using Scan and legalMoves)
                piece->Scan(gameBoard);// Scan possible moves
                bool movable = false;
                Square **legalMoves = piece->getLegalMoves();
                if (legalMoves != nullptr)
                {
                    int i = 0;
                    while(legalMoves[i] != nullptr)
                    {
                        if (end == legalMoves[i])
                        {
                            Piece *tempDisplaced = player1->DoMove(startIndex, endIndex, temp);
                            delete tempDisplaced;
                            player1->scanForCheck(findKing(temp, 0), temp);
                            if (player1->getIsChecked() == false)
                            {
                                movable = true;
                            }
                            break;
                            
                        }  
                        
                        i++;

                        
                    }
                    
                }
                delete temp;
                if (movable == true)
                {
                    Piece *displaced = player1->DoMove(startIndex, endIndex, gameBoard);
                    if (displaced != nullptr)
                    {
                        player2->getRidOfPiece(*displaced);
                        delete displaced;
                    }
                    turn += 1;
                    drawBoard();
                    if (checkMate(gameBoard, player2, 1))
                    {
                        whitePoints += 1;
                        endGame();
                    }    
                }
            
                //TODO, Check whether the move leaves own King in check // in PROGRESS

                //TODO, execute the move if everything passes
        
                //TODO, Update turn and redraw board
            }
        } else {
            //Player 1 is computer
            Move botMove = bot1->getMove(gameBoard, 0);
            if (botMove.start == nullptr){
                return;     
            }
            int startIndex = botMove.start->getCoordinates();
            int endIndex = botMove.end->getCoordinates();
            Piece *displaced = player1->DoMove(startIndex, endIndex, gameBoard);
            if (displaced != nullptr)
            {
                player2->getRidOfPiece(*displaced);
                delete displaced;
            }
            turn += 1;
            drawBoard();
            if (checkMate(gameBoard, player2, 1))
            {
                whitePoints += 1;
                endGame();
            }
            
            //TODO, call the computer scan, then execute the move (the move should always be valid due to the scan)
        }
    }
    else{
        //Player 2 turn
        if (typeid(*player2) == typeid(HumanPlayer)){
            //Player 2 is human
            cin >> startSquare;
            cin >> endSquare;

            if (startSquare.length() != 2 || endSquare.length() != 2){
                //Wrong inputs for length
                return;
            } else if (letters.find(startSquare[0]) == string::npos || letters.find(endSquare[0]) == string::npos){
                //Wrong format for letters
                return;
            } else if (numbers.find(startSquare[1]) == string::npos || numbers.find(endSquare[1]) == string::npos){
                //Wrong format for number
                return;
            } else {
                //The inputs are correct, process the move

                //TODO, convert the input from "a1" to "0"           
                int startX = startSquare[0] - 'a';
                int startY = startSquare[1] - '1';
                int endX = endSquare[0] - 'a';
                int endY = endSquare[1] - '1';// Convert coordinates
                
                int startIndex = 8 * startY + startX;
                int endIndex = 8 * endY + endX;// Convert coordinates to board indices

                //TODO, check if there is a piece on the start square
                Square* start = gameBoard->getBoard()[startIndex];
                Square* end = gameBoard->getBoard()[endIndex];
                
                Piece* piece = start->getOccupant();
                if (piece == nullptr){
                    return;
                }

                //TODO, check the side of the piece
                if (piece->getSide() != turn%2){ //0 is white, 1 is black
                    return;
                }
                //Create Temporary Board
                Board *temp = new Board(*gameBoard);
                //TODO, check if the destination is a valid move (using Scan and legalMoves)
                piece->Scan(gameBoard);// Scan possible moves
                bool movable = false;
                Square **legalMoves = piece->getLegalMoves();
                if (legalMoves != nullptr)
                {
                    int i = 0;
                    while(legalMoves[i] != nullptr)
                    {
                        if (end == legalMoves[i])
                        {
                            Piece *tempDisplaced = player2->DoMove(startIndex, endIndex, temp);
                            delete tempDisplaced;
                            player2->scanForCheck(findKing(temp, 1), temp);
                            if (player2->getIsChecked() == false)
                            {
                                movable = true;
                            }
                            break;
                            
                        }  
                       
                        i++;

                        
                    }
                    
                    
                }
                delete temp;
                if (movable == true)
                {
                    Piece *displaced = player2->DoMove(startIndex, endIndex, gameBoard);
                    if (displaced != nullptr)
                    {
                        player1->getRidOfPiece(*displaced);
                        delete displaced;
                    }
                    turn += 1;
                    drawBoard();
                    if (checkMate(gameBoard, player1, 0))
                    {
                        blackPoints += 1;
                        endGame();
                    }    
                }
                
            //TODO, just copy from player 1, adjust for sides
        }
    }
        else {
            //Player 2 is computer
            Move botMove = bot2->getMove(gameBoard, 1);
            if (botMove.start == nullptr)
            { 
                return; 
            }
            int startIndex = botMove.start->getCoordinates();
            int endIndex = botMove.end->getCoordinates();
            Piece *displaced = player2->DoMove(startIndex, endIndex, gameBoard);
            if (displaced != nullptr)
            {
                player1->getRidOfPiece(*displaced);
                delete displaced;
            };
            turn += 1;
           // cout << "DEBUG: Computer move executed. Printing board..." << endl;

            drawBoard();
            //cout << "DEBUG: Computer move done." << endl;

            if (checkMate(gameBoard, player1, 0))
            {
                blackPoints += 1;
                endGame();
            }
            //TODO, same as player 1 computer
        }
    }
}

bool GameMaster::getIsPlaying()
{
    return(isPlaying);
}

void GameMaster::Resign()
{
    if ((turn%2) == 0)
    {
         blackPoints += 1;
         cout << "Black wins!" << endl;
         endGame();
    }
    else
    {
        whitePoints += 1;
        cout << "White wins!" <<endl;
        endGame();
    }
}

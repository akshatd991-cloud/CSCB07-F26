#include "GameMaster.h"
#include <iostream>
#include <typeinfo>
#include <string>
#include "HumanPlayer.h"
#include "ComPlayer.h"
#include <utility>
using namespace std;

GameMaster::GameMaster(): 
    gameBoard{new Board}, isPlaying{false}, turn{0}, player1{nullptr}, player2{nullptr}
{}


struct Move
{
    Square* start;
    Square* end;
};


void GameMaster::drawBoard(){
    cout << gameBoard << endl;
}

bool GameMaster::checkMate(){
    return false; //Temporary
}

void GameMaster::startGame(std::string p1, std::string p2){
    if (p1 == "human"){
        player1 = new HumanPlayer;
    } else { //if the player is not "human" then it is "computer[x]", where x is a single digit for the difficulty
        int botDiff = p1[9] - '0'; //converts the digit char into an int
        player1 = new ComputerPlayer(botDiff);
    }

    if (p2 == "human"){
        player2 = new HumanPlayer;
    } else {
        int botDiff = p2[9] - '0';
        player2 = new ComputerPlayer(botDiff);
    }

    isPlaying = true;
    gameBoard->setupBoard();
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
                Board *temp = new Board(*gameboard);
                Square **tempArr
                //TODO, check if the destination is a valid move (using Scan and legalMoves)
                piece->Scan(temp);// Scan possible moves
                bool movable = false;
                Square **legalMoves = piece->getLegalMoves();
                if (legalMoves != nullptr)
                {
                    int i = 0;
                    while(legalMoves[i] != nullptr)
                    {
                        if (end == legalMoves[i])
                        {
                            tempArr[startIndex].setOccupant(nullptr); 
                            tempArr[endIndex].setOccupant(piece);
                            break;
                            
                        }  
                        player1.scanForCheck();
                        if (player1.isChecked() == false)
                        {
                            movable = true;
                        }
                        i++

                        if (movable=true)
                        {
                            delete temp;
                            Piece *displaced = DoMove(startIndex, endIndex, board)
                            player2.getRidOfPiece(displaced);
                            delete displaced;
                        }
                    }
                    
                }
                
                turn += 1;
                drawBoard()
                //TODO, Check whether the move leaves own King in check // in PROGRESS

                //TODO, execute the move if everything passes
        
                //TODO, Update turn and redraw board
            }
        } else {
            //Player 1 is computer
            Move botMove = player1.BotMove(board);
            startIndex = botMove.start->getCoordinates();
            endIndex = botMove.end->getCoordinates();
            Piece *displaced = DoMove(startIndex, endIndex, board);
            player2.getRidOfPiece(displaced);
            delete displaced;
            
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
                Board *temp = new Board(*gameboard);
                Square **tempArr
                //TODO, check if the destination is a valid move (using Scan and legalMoves)
                piece->Scan(temp);// Scan possible moves
                bool movable = false;
                Square **legalMoves = piece->getLegalMoves();
                if (legalMoves != nullptr)
                {
                    int i = 0;
                    while(legalMoves[i] != nullptr)
                    {
                        if (end == legalMoves[i])
                        {
                            tempArr[startIndex].setOccupant(nullptr); 
                            tempArr[endIndex].setOccupant(piece);
                            break;
                            
                        }  
                        player1.scanForCheck();
                        if (player1.isChecked() == false)
                        {
                            movable = true;
                        }
                        i++

                        if (movable=true)
                        {
                            delete temp;
                            Piece *displaced = DoMove(startIndex, endIndex, board)
                            player1.getRidOfPiece(displaced);
                            delete displaced;
                        }
                    }
                    
                }
                
                turn += 1;
                drawBoard()
            //TODO, just copy from player 1, adjust for sides
        } else {
            //Player 2 is computer
            Move botMove = player1.BotMove(board);
            startIndex = botMove.start->getCoordinates();
            endIndex = botMove.end->getCoordinates();
            Piece *displaced = DoMove(startIndex, endIndex, board);
            player2.getRidOfPiece(displaced);
            delete displaced;
            //TODO, same as player 1 computer
        }
    }
}

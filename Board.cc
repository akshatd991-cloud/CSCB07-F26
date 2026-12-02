#include "Board.h"
#include "Piece.h"
#include "Square.h"
#include <utility>
#include <string>
#include <unordered_map>

Board::Board(): boardArr{new Square*[64]}
{
    for (int i = 0; i < 8; ++i){
        for (int j = 0; j < 8; ++j){
            boardArr[8*i + j] = new Square(j, i);
        }
    }
}

Board::Board(const Board &other): boardArr{new Square*[64]} {
    for (int i = 0; i < 64; ++i){
        boardArr[i] = new Square(*other.boardArr[i]); // copy Square pos
        
    }
    for (int i = 0; i<64; ++i){
        Piece *p = other.boardArr[i]->getOccupant();
        if (p != nullptr) boardArr[i]->setOccupant(p->clone(boardArr[i]));
    }
}

Board::Board(Board &&other): boardArr{other.boardArr} {
    other.boardArr = nullptr;
}

Board &Board::operator=(const Board &other){
    if (&other == this) return *this;
    
    Square **newBoard = new Square*[64];
    for (int i = 0; i < 64; ++i)  
    {
        newBoard[i] = new Square(*other.boardArr[i]);
    }
    for (int i = 0; i<64; ++i)
    {
        Piece *piece = other.boardArr[i]->getOccupant();
        if (piece != nullptr)
        {
            newBoard[i]->setOccupant(piece->clone(newBoard[i]));
        }
    }
    clearBoard(); //Clear Stray Pieces
    if (boardArr != nullptr)
    {
        for (int i = 0; i<64; ++i)
        {
            delete boardArr[i];
        }
        delete[] boardArr;
    }
    
    boardArr = newBoard;
    

    return *this;
}

Board &Board::operator=(Board &&other){
    if (&other == this) return *this;
    clearBoard();

    if (boardArr != nullptr){
        for (int i = 0; i < 64; ++i){
            delete boardArr[i];
        }
        delete[] boardArr;
    }

    boardArr = other.boardArr;
    other.boardArr = nullptr;

    return *this;
}

Board::~Board(){
    clearBoard();

    if (boardArr != nullptr){
        for (int i = 0; i < 64; ++i){
            delete boardArr[i];
        }
        delete[] boardArr;
    }
}

void Board::clearBoard(){
    if (boardArr == nullptr){
        return;
    }

    for (int i = 0; i < 64; ++i){
        if (boardArr[i]->getOccupant() != nullptr)
        {
            delete boardArr[i]->getOccupant();
            boardArr[i]->setOccupant(nullptr);
        }
        
    }
}

Square** Board::getBoard(){
    return boardArr;
}

Square** Board::getBoard() const{
    return boardArr;
}

void Board::setupBoard(){ //Setup a classic chess board
    clearBoard();
    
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

    for (int i = 0; i<64; i++){
        if (board.contains(i)) {
            switch (board.at(i)){
                case 'R':
                    boardArr[i]->setOccupant(new Rook((i<32) ? 0 : 1, boardArr[i]));
                    break;
                case 'N':
                    boardArr[i]->setOccupant(new Knight((i<32) ? 0 : 1, boardArr[i]));
                    break;
                case 'B':
                    boardArr[i]->setOccupant(new Bishop((i<32) ? 0 : 1, boardArr[i]));
                    break;
                case 'Q':
                    boardArr[i]->setOccupant(new Queen((i<32) ? 0 : 1, boardArr[i]));
                    break;
                case 'K':
                    boardArr[i]->setOccupant(new King((i<32) ? 0 : 1, boardArr[i]));
                    break;
                default:
                    break;
                
            }
        }
    }

    for (int i = 8; i < 16; ++i){
        //White Pawns 
        boardArr[i]->setOccupant(
            new Pawn(0, boardArr[i])
        );
    }

    for (int i = 48; i < 56; ++i){
        //Black Pawns
        boardArr[i]->setOccupant(
            new Pawn(1, boardArr[i])
        );
    }

}

bool Board::isCheck(){
    for (int i = 0; i < 64; ++i){

        Piece* piece = boardArr[i]->getOccupant();

        if (piece != nullptr && piece->getIsChecked()){
            return true;
        }
    }

    return false;
}

std::ostream& operator<<(std::ostream& out, const Board& board){
    Square** arr = board.getBoard();
    Piece* current;
    for (int i = 7; i >= 0; --i){
        out << (i + 1) << " ";
        for (int j = 0; j < 8; ++j){//a to h
            current = arr[8 * i + j]->getOccupant();

            if (current == nullptr){
                //white""，black"_"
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


std::ostream& operator<<(std::ostream& out, Board* board){

    if (board == nullptr){
        return out;
    }

    return out << *board;
}

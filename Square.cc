#include "Square.h"
#include "Piece.h"
#include <string>

Square::Square(int posX, int posY): occupant{nullptr}, posX{posX}, posY{posY} 
{
    char cooH = 97 + posX; //horizontal coordinates (97 being ASCII for 'a', posX 0)
    coordinates += cooH;
    coordinates += std::to_string(posY+1); //Because we use the line numbers 0-7, but the line numbers displayed in chess are 1-8
}

Square::Square(const Square &other):coordinates{other.coordinates},occupant{nullptr},posX{other.posX},posY{other.posY}{}


Piece *Square::getOccupant() const{
    return occupant;
}

void Square::setOccupant(Piece* piece){
    occupant = piece;
    if (piece != nullptr)
    {
        piece->setPos(this);
    }
        
        //Square doesn't decide if they can eat. It is only responsible for saving the current chess piece pointer.
}

int Square::getCoordinates() const{
    return (8*posY + posX);
}

int Square::getPosX() const{
    return posX;
}

int Square::getPosY() const{
    return posY;
}

std::string Square::getCoordinateString() const{
    return coordinates;
}

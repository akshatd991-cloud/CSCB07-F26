#ifndef PIECE_H
#define PIECE_H

class Board;
class Square;

class Piece{
    int side; //0 white, 1 black
    int pointVal;
    bool isChecked;
    bool hasMoved;
    char name; //CONVENTION : always put the name is lowercase. Uppercase is handled but the getName function

    protected:
        Square* currentPos;
        Square** legalMoves;

        void clearLegalMoves();//Clear the movement position calculated previously
        void addLegalMove(Square* square);//Add a valid target cell to the array.
    
    public:
        Piece(char name, int value, int side, Square * startPos);
        
        virtual ~Piece();//add virtual destructor

        virtual void Scan(Board* gameBoard) = 0;

        virtual Piece* clone(Square* newPos) const = 0; //add for deepcopy

        virtual void Move();
        Square* getPos() const;
        void setPos(Square* newPos);
        bool getIsChecked() const;
        char getName() const;
        int getSide() const;
        Square** getLegalMoves() const;
        int getValue() const;
        bool getHasMoved() const;
        void setHasMoved(bool moved);
};

class Bishop : public Piece {
public:
    Bishop(int side, Square* startPos);
    void Scan(Board* gameBoard) override;
    Piece* clone(Square* newPos) const override;
     
};

class King : public Piece {
public:
    King(int side, Square* startPos);
    void Scan(Board* gameBoard) override;
    Piece* clone(Square* newPos) const override;
    void Castle();
     
};

class Knight : public Piece {
public:
    Knight(int side, Square* startPos);
    void Scan(Board* gameBoard) override;
    Piece* clone(Square* newPos) const override;
     
};

class Pawn : public Piece {
public:
    Pawn(int side, Square* startPos);
    void Scan(Board* gameBoard) override;
    Piece* clone(Square* newPos) const override;
    void EnPassant();   
};

class Queen : public Piece {
public:
    Queen(int side, Square* startPos);
    void Scan(Board* gameBoard) override;
    Piece* clone(Square* newPos) const override;
     
};

class Rook : public Piece {
public:
    Rook(int side, Square* startPos);
    void Scan(Board* gameBoard) override;
    Piece* clone(Square* newPos) const override;
    void Castle();
     
};

#endif

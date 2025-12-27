#pragma once
#include "Point.h"


class Piece
{
protected:
    Point position;
    bool alive;
    char symbol;
    bool isWhite;


public:
    /*
    Constructor with parameters
    Gets:const Point& position, char symbol
    */
    Piece(const Point& position, char symbol);

    /*
    Dnstructor
    Gets:const Point& position, char symbol
    */
    virtual ~Piece();

    // The basic check for eacg of the inhereted classes (Pure virtual here)
    virtual bool isMoveLegal(const Point& from, const Point& to) const = 0;

    virtual void move(const Point& to);

    Point getPosition() const;

    // Setter for the position 
    void setPosition(const Point& p);

    // Returns if the piece is alive'
    // Input: none
    // Output: alive - true, otherwise - false
    bool isAlive() const;

    // Returns the symbol of the piece
    // Input: none
    // Output: the symbol
    char getSymbol() const;

    // Setter for the symbol
    // Input: the symbol
    // Output: none
    void setSymbol(const char symbol);

    // Getter for is white
    // Input: none
    // Output: white - true, otherwise - false
    bool isWhitePiece() const;
};
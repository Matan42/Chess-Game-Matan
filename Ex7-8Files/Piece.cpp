
#include "Piece.h"
Piece::Piece(const Point& position, char symbol)
{
    this->position = position;
    this->alive = true;
    setSymbol(symbol);
}

Piece::~Piece() {}

// Just moving the piece to the new position
void Piece::move(const Point& to)
{
    this->position = to;
}

// All the function below do not need much explanation the name says it all
Point Piece::getPosition() const
{
    return this->position;
}

void Piece::setPosition(const Point& p)
{
    this->position = p;
}

bool Piece::isAlive() const
{
    return this->alive;
}

char Piece::getSymbol() const
{
    return this->symbol;
}

void Piece::setSymbol(const char symbol)
{
    if (symbol == 'R' || symbol == 'P' || symbol == 'B' || symbol == 'Q' || symbol == 'N' || symbol == 'K')
    {
        this->isWhite = true;
        this->symbol = symbol;
    }
    else if (symbol == 'r' || symbol == 'p' || symbol == 'b' || symbol == 'q' || symbol == 'n' || symbol == 'k')
    {
        this->isWhite = false;
        this->symbol = symbol;
    }
    // If the symbol is none from the above we put #
    else
    {
        this->symbol = '#';
        // Does not matter the color for now 
        this->isWhite = true;
    }

}


bool Piece::isWhitePiece() const
{
    return isWhite;
}

#include "Knight.h"
#include <cmath>

Knight::Knight(const Point& position, char symbol)
    : Piece(position, symbol)
{
}

bool Knight::isMoveLegal(const Point& from, const Point& to) const
{
    // Variables
    int dx = 0, dy = 0;
    
    dx = std::abs(to.getX() - from.getX());
    dy = std::abs(to.getY() - from.getY());

    // Knight moves in L shape: (2,1) or (1,2)
    return (dx == 2 && dy == 1) || (dx == 1 && dy == 2);
}

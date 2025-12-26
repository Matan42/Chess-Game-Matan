#include "King.h"
#include <cmath>

King::King(const Point& position, char symbol)
    : Piece(position, symbol)
{
}

bool King::isMoveLegal(const Point& from, const Point& to) const
{
    int dx = std::abs(to.getX() - from.getX());
    int dy = std::abs(to.getY() - from.getY());

    // must move and only one square in any direction
    if ((dx <= 1 && dy <= 1) && !(dx == 0 && dy == 0))
    {
        return true;
    }
    else
    {
        return false;
    }
  
}

#include "Bishop.h"
#include <cmath>

Bishop::Bishop(const Point& position, char symbol)
    : Piece(position, symbol)
{
}

bool Bishop::isMoveLegal(const Point& from, const Point& to) const
{
    // Variabels
    int dx = 0, dy = 0;

    dx = std::abs(to.getX() - from.getX());
    dy = std::abs(to.getY() - from.getY());

    // must move
    if (dx == 0 && dy == 0)
        return false;

    // bishop moves only diagonally
    if (dx != dy)
        return false;

    return true;
}

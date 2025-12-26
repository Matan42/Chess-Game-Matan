#include "Queen.h"

Queen::Queen(const Point& position, char symbol)
    : Piece(position, symbol)
{
}


bool Queen::isMoveLegal(const Point& from, const Point& to) const
{
    // Variabels
    int dx = 0, dy = 0;

    dx = std::abs(to.getX() - from.getX());
    dy = std::abs(to.getY() - from.getY());

    // must move
    if (dx == 0 && dy == 0)
        return false;


    if (!((dx == 0 || dy == 0) || (dx == dy)))//Combination of Rook and Bishop isMoveLeagal
    {
        return false;
    }
    return true;

 
}

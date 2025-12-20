#include "Pawn.h"
#include <cmath>

Pawn::Pawn(const Point& position, char symbol)
    : Piece(position, symbol)
{
}

bool Pawn::isMoveLegal(const Point& from, const Point& to) const
{
    // Variables
    int dx = 0, dy = 0, direction = 0, startRow = 0;

    dx = to.getX() - from.getX();
    dy = to.getY() - from.getY();

    direction = isWhitePiece() ? -1 : 1;
    startRow = isWhitePiece() ? 6 : 1;

    // Move forward by one
    if (dx == 0 && dy == direction)
        return true;

    // First move: forward by two
    if (dx == 0 && dy == 2 * direction && from.getY() == startRow)
        return true;

    // Diagonal capture (shape only)
    if (std::abs(dx) == 1 && dy == direction)
        return true;

    return false;
}

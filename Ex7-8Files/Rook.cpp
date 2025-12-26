#include "Rook.h"
#include "ChessGame.h"
Rook::Rook(const Point& position, char symbol)
    : Piece(position, symbol)
{
}

bool Rook::isMoveLegal(const Point& from, const Point& to) const
{

    //  Have to move diagnoal or horizontal
    bool sameRow = (from.getY() == to.getY());
    bool sameCol = (from.getX() == to.getX());

    if (!sameRow && !sameCol)
    {
        return false;
    }

    // didn't move
    if (from == to)
    {
        return false;
    }

    return true;
}
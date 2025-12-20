#include "Rook.h"
#include "ChessGame.h"
Rook::Rook(const Point& position, bool isWhite)
    : Piece(position,isWhite ? 'R' : 'r')
{
}

bool Rook::isMoveLegal(const Point& from,const Point& to,const Board& board) const
{
    //If out of board
    if (!to.isValid())
    {
        return false;
    }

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

    // check if the path is ok
    if (!board.isPathClear(from, to))
    {
        return false;
    }

   
    Piece* target = board.getPieceAt(to);
    if (target != nullptr)
    {   //Check if it eats it's own piece
        bool sameColor = ChessGame::isUpper(target->getSymbol()) && ChessGame::isUpper(this->symbol);
           
        if (sameColor)
        {
            return false;
        }
    }

    return true;
}

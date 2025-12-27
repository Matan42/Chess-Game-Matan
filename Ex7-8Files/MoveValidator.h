#pragma once
#include "Board.h"
#include "Point.h"

class MoveValidator
{
public:
    // Take care of realy every thing you can think about revolving the validation of moving
    // Input: the board and the move that we want to make (two point from and to (Where we want to land))
    // Output: the code that the action needs
    static int validateAndMove(Board& board, const Point& from, const Point& to);

private:
};

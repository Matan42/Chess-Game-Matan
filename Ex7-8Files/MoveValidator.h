#pragma once
#include "Board.h"
#include "Point.h"
#include <string>

class MoveValidator
{
public:
    // Gets a move checks if it is valid if it is make it + even if not valid return a code so the board can send it to the GUI
    static int validateAndMove(Board& board, const Point& from, const Point& to);

private:
	// Because pawn move are special we have a special function to validate them (Also for the future en passont promotion if we are going to do)
    static bool validatePawnMove(Board& board, Piece* pawn,
        const Point& from, const Point& to);
};

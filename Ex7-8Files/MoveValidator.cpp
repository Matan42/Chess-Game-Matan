#include "MoveValidator.h"
#include <cmath>

int MoveValidator::validateAndMove(Board& board,
    const Point& from,
    const Point& to)
{
	// Check the points validity
    if (!from.isValid() || !to.isValid())
        return 5;

    // If source point and destations
    if (from == to)
        return 7;

	// Checking if there is a piece at the source 
    Piece* piece = board.getPieceAt(from);

    if (!piece)
		return 2;

    if (piece->isWhitePiece() != board.isWhiteTurn())
		return 3;

	// Checking which player's turn it is
    Piece* target = board.getPieceAt(to);
    if (target && target->isWhitePiece() == piece->isWhitePiece())
        return 3;
    


    char s = piece->getSymbol();

    // Check for "sliding" pieces
    if (s == 'B' || s == 'b' || s == 'R' || s == 'r' || s == 'Q' || s == 'q')
    {
        if (!board.isPathClear(from, to))
            return 6;
    }
   
	// All the pieces except pawn (General handling)
    if (s != 'P' && s != 'p')
    {
        if (!piece->isMoveLegal(from, to))
        {
			return 6;
        }
	}


    // Pawn special handling
    if (s == 'P' || s == 'p')
    {
		// Variables
		int dx = 0, dy = 0, dir = 0, midY = 0;

        dx = to.getX() - from.getX();
        dy = to.getY() - from.getY();
        dir = piece->isWhitePiece() ? -1 : 1;

        // diagonal must capture
        if (std::abs(dx) == 1 && dy == dir)
        {
            if (!target)
                return 6;
        }

        // forward move must be empty
        if (dx == 0)
        {
            if (std::abs(dy) > 2)
                return 6;

            if (target)
                return 6;

            // double step: middle square must be empty
            if (std::abs(dy) == 2)
            {
				// Can do a double step only from starting position
				int startRow = piece->isWhitePiece() ? 6 : 1;
				if (from.getY() != startRow)
					return 6;

                midY = from.getY() + dir;
                if (board.getPieceAt(Point(from.getX(), midY)) != nullptr)
                    return 6;
            }
        }
    }


    //Try to move while in check
    if (board.isInCheck(board.isWhiteTurn()))
    {
    //    return 6;
    }


    if (board.wouldCauseSelfCheck(from, to))
    {
        return 4;
    }

	

	// Do the move and because we reached here it is valid plus switch the turn  
    board.movePieceRaw(from, to);
	board.switchTurn();
    return 0;
}


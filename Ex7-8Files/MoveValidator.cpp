#include "MoveValidator.h"
#include <cmath>

int MoveValidator::validateAndMove(Board& board,
    const Point& from,
    const Point& to)
{
	// Check the points validity
    if (!from.isValid() || !to.isValid())
        return 1;

	// Checking if there is a piece at the source 
    Piece* piece = board.getPieceAt(from);
    if (!piece)
        return 2;

	// Checking which player's turn it is
    if (piece->isWhitePiece() != board.isWhiteTurn())
        return 3;

	// Checking if the target square has a piece of the same color
    Piece* target = board.getPieceAt(to);
    if (target && target->isWhitePiece() == piece->isWhitePiece())
        return 5;

    char s = piece->getSymbol();

	// The most general move legality check
    if (!piece->isMoveLegal(from, to))
    {
        // Knight illegal board move = 6 (Becasue it shows that there is a problem moving in the board and not the piece itself)
        if (piece->getSymbol() == 'N' || piece->getSymbol() == 'n')
            return 6;

        return 4;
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

	// Check for "sliding" pieces
    if (s == 'B' || s == 'b' || s == 'R' || s == 'r' || s == 'Q' || s == 'q')
    {
        if (!board.isPathClear(from, to))
            return 6;
    }

	// Do the move and because we reached here it is valid
    board.movePieceRaw(from, to);
    return 0;
}


bool MoveValidator::validatePawnMove(Board& board,
    Piece* pawn,
    const Point& from,
    const Point& to)
{
	int dx = 0, dy = 0, dir = 0, midY = 0;

    dx = to.getX() - from.getX();
    dy = to.getY() - from.getY();
    dir = pawn->isWhitePiece() ? -1 : 1;

    // אלכסון – חייב לאכול
    if (std::abs(dx) == 1 && dy == dir)
        return board.getPieceAt(to) != nullptr;

	// In front has to be empty
    if (dx == 0)
    {
        if (board.getPieceAt(to) != nullptr)
            return false;

        if (std::abs(dy) == 2)
        {
            midY = from.getY() + dir;
            if (board.getPieceAt(Point(from.getX(), midY)) != nullptr)
                return false;
        }
        return true;
    }

    return false;
}

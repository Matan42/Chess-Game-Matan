#include "MoveValidator.h"
#include <cmath>

int MoveValidator::validateAndMove(Board& board,
    const Point& from,
    const Point& to)
{
    if (!from.isValid() || !to.isValid())
        return 1;

    Piece* piece = board.getPieceAt(from);
    if (!piece)
        return 2;

    if (piece->isWhitePiece() != board.isWhiteTurn())
        return 3;

    if (!piece->isMoveLegal(from, to))
        return 4;

    char s = piece->getSymbol();

	// Blocks for the "sliding" pieces
    if (s == 'B' || s == 'b' || s == 'R' || s == 'r' || s == 'Q' || s == 'q')
    {
        if (!board.isPathClear(from, to))
            return 6;
    }

    Piece* target = board.getPieceAt(to);
    if (target && target->isWhitePiece() == piece->isWhitePiece())
        return 5;

    if (s == 'P' || s == 'p')
    {
        if (!validatePawnMove(board, piece, from, to))
            return 4;
    }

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

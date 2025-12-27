#include "MoveValidator.h"
#include <cmath>

int MoveValidator::validateAndMove(Board& board,
    const Point& from,
    const Point& to)
{
    // Check the points validity
    if (!from.isValid() || !to.isValid())
        return 5;

    // Same square
    if (from == to)
        return 7;

    // Source piece
    Piece* piece = board.getPieceAt(from);
    if (!piece)
        return 2;

    // Wrong turn
    if (piece->isWhitePiece() != board.isWhiteTurn())
        return 2;

    Piece* target = board.getPieceAt(to);

    // Own piece on destination
    if (target && target->isWhitePiece() == piece->isWhitePiece())
        return 3;

    char s = piece->getSymbol();

    // Check for "sliding" pieces
    if (s == 'B' || s == 'b' || s == 'R' || s == 'r' || s == 'Q' || s == 'q' || s == 'K' || s == 'k')
    {
        if (!board.isPathClear(from, to))
            return 6;
    }

    // Non-pawn pieces
    if (s != 'P' && s != 'p')
    {
        if (!piece->isMoveLegal(from, to))
            return 6;
    }
    else
    {
        // Pawn logic
        int dx = to.getX() - from.getX();
        int dy = to.getY() - from.getY();
        int dir = piece->isWhitePiece() ? -1 : 1;

        // Diagonal capture
        if (std::abs(dx) == 1 && dy == dir)
        {
            if (!target)
                return 6;
        }
        // Forward move
        else if (dx == 0)
        {
            if (dy != dir && dy != 2 * dir)
                return 6;

            if (target)
                return 6;

            // Double step
            if (dy == 2 * dir)
            {
                int startRow = piece->isWhitePiece() ? 6 : 1;
                if (from.getY() != startRow)
                    return 6;

                int midY = from.getY() + dir;
                if (board.getPieceAt(Point(from.getX(), midY)))
                    return 6;
            }
        }
        else
        {
            return 6;
        }
    }

    // Self check
    if (board.wouldCauseSelfCheck(from, to))
        return 4;

    // Perform move
    board.movePieceRaw(from, to);

	
    if (board.isInCheck(!piece->isWhitePiece()))
    {
        return 1;
    }

    // Check for mate
    if (board.isMate(!piece->isWhitePiece()))
    {
        return 8;
    }

    board.switchTurn();
    return 0;
}

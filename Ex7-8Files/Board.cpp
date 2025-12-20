#include "Board.h"
#include "Pawn.h"
#include <cmath>

// Constructor / Destructor
Board::Board()
{
    // Variables
    int i = 0, j = 0;

    // We initialize the board with nullptrs
    for (i = 0; i < BOARD_SIZE; ++i)
    {
        for (j = 0; j < BOARD_SIZE; ++j)
        {
            board[i][j] = nullptr;
        }
    }

    whiteTurn = true;
    initBoard();
}

Board::~Board()
{
    clearBoard();
}

// Private helpers
void Board::clearBoard()
{
    // Variables
    int i = 0, j = 0;

    for (i = 0; i < BOARD_SIZE; ++i)
    {
        for (j = 0; j < BOARD_SIZE; ++j)
        {
            if (board[i][j] != nullptr)
            {
                delete board[i][j];
                board[i][j] = nullptr;
            }
        }
    }
}

bool Board::isInsideBoard(const Point& p) const
{
    return p.isValid();
}

// Public methods
Piece* Board::getPieceAt(const Point& p) const
{
    if (!isInsideBoard(p))
        return nullptr;

    return board[p.getY()][p.getX()];
}

bool Board::isWhiteTurn() const
{
    return whiteTurn;
}

int Board::movePiece(const Point& from, const Point& to)
{
    // Check borders
    if (!isInsideBoard(from) || !isInsideBoard(to))
        return 1; // invalid position

    // Checking source piece
    Piece* piece = getPieceAt(from);
    if (piece == nullptr)
        return 2; // no piece at source

    // Check turn
    if (piece->isWhitePiece() != whiteTurn)
        return 3; // wrong turn

    // Check validity of move for the piece
    if (!piece->isMoveLegal(from, to))
        return 4; // illegal move for piece

    // Pawn diagonal move requires capture
    if ((piece->getSymbol() == 'P' || piece->getSymbol() == 'p') &&
        std::abs(to.getX() - from.getX()) == 1 &&
        to.getY() - from.getY() == (piece->isWhitePiece() ? -1 : 1) &&
        getPieceAt(to) == nullptr)
    {
        return 4;
    }

    // Pawn forward move must land on empty square
    if ((piece->getSymbol() == 'P' || piece->getSymbol() == 'p') &&
        from.getX() == to.getX() &&
        getPieceAt(to) != nullptr)
    {
        return 6; // pawn blocked
    }

    // Knight can jump, others cannot
    if (piece->getSymbol() != 'N' && piece->getSymbol() != 'n')
    {
        if (!isPathClear(from, to))
            return 6; // path blocked
    }

    // Check destination
    Piece* target = getPieceAt(to);
    if (target != nullptr)
    {
        // You can not capture your own piece
        if (target->isWhitePiece() == piece->isWhitePiece())
            return 5; // same color

        delete target;
        board[to.getY()][to.getX()] = nullptr;
    }

    // Do the move
    board[to.getY()][to.getX()] = piece;
    board[from.getY()][from.getX()] = nullptr;
    piece->move(to);

    // Switch turn
    whiteTurn = !whiteTurn;

    return 0; // success
}

void Board::initBoard()
{
    // Variables
    int i = 0;

    // For now we only initialize pawns
    for (i = 0; i < BOARD_SIZE; ++i)
    {
        board[1][i] = new Pawn(Point(i, 1), 'p'); // black pawns
        board[6][i] = new Pawn(Point(i, 6), 'P'); // white pawns
    }
}

bool Board::isPathClear(const Point& from, const Point& to) const
{
    // Variables
    int dx = 0, dy = 0, stepX = 0, stepY = 0, x = 0, y = 0;

    dx = to.getX() - from.getX();
    dy = to.getY() - from.getY();

    stepX = (dx == 0) ? 0 : (dx > 0 ? 1 : -1);
    stepY = (dy == 0) ? 0 : (dy > 0 ? 1 : -1);

    x = from.getX() + stepX;
    y = from.getY() + stepY;

    while (x != to.getX() || y != to.getY())
    {
        if (board[y][x] != nullptr)
            return false;

        x += stepX;
        y += stepY;
    }

    return true;
}
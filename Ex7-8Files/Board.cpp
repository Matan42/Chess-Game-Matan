#include "Board.h"
#include "Pawn.h"
#include "Knight.h"
#include "Bishop.h"
#include "Rook.h"
#include "Queen.h"
#include "King.h"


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

	// Put everywhere on the board nullptr and delete the pieces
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


// Public methods
// Getting the piece at the given point
Piece* Board::getPieceAt(const Point& p) const
{
    if (!p.isValid())
        return nullptr;

    return board[p.getY()][p.getX()];
}

bool Board::isWhiteTurn() const
{
    return whiteTurn;
}


void Board::movePieceRaw(const Point& from, const Point& to)
{
	// Just moving the piece without any validation (All of the validation is in MoveValidator)
    Piece* piece = board[from.getY()][from.getX()];
    Piece* target = board[to.getY()][to.getX()];

	// IF capturing we need to delete the target piece
    if (target)
        delete target;

	// Moving the piece and clearing the from position
    board[to.getY()][to.getX()] = piece;
    board[from.getY()][from.getX()] = nullptr;
    piece->move(to);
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

	// Check each square along the path until reaching the destination to know if clear or not
    while (x != to.getX() || y != to.getY())
    {
        if (board[y][x] != nullptr)
            return false;

        x += stepX;
        y += stepY;
    }

    return true;
}


void Board::switchTurn()
{
    whiteTurn = !whiteTurn;
}


void Board::initBoard()
{
	// Variables
	int  i = 0;

	// Placing Pawns
    for (i = 0; i < BOARD_SIZE; ++i)
    {
        board[1][i] = new Pawn(Point(i, 1), 'p');
        board[6][i] = new Pawn(Point(i, 6), 'P');
    }

	// Knights
    board[0][1] = new Knight(Point(1, 0), 'n');
    board[0][6] = new Knight(Point(6, 0), 'n');
    board[7][1] = new Knight(Point(1, 7), 'N');
    board[7][6] = new Knight(Point(6, 7), 'N');

    // Bishops
    board[0][2] = new Bishop(Point(2, 0), 'b');
    board[0][5] = new Bishop(Point(5, 0), 'b');
    board[7][2] = new Bishop(Point(2, 7), 'B');
    board[7][5] = new Bishop(Point(5, 7), 'B');

    // Rooks
    board[0][0] = new Rook(Point(0, 0), 'r');
    board[0][7] = new Rook(Point(7, 0), 'r');
    board[7][0] = new Rook(Point(0, 7), 'R');
    board[7][7] = new Rook(Point(7, 7), 'R');

    // Queens
    board[0][3] = new Queen(Point(3, 0), 'q');
    board[7][3] = new Queen(Point(3, 7), 'Q');

    // Kings
    board[0][4] = new King(Point(4, 0), 'k');
    board[7][4] = new King(Point(4, 7), 'K');
}

Point Board::findKing(bool whiteKing) const
{
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            Piece* p = board[y][x];
            if (p && p->getSymbol() == (whiteKing ? 'K' : 'k'))
            {
                return p->getPosition();
            }
        }
    }

    return Point(-1, -1);
}

bool Board::isInCheck(bool white) const
{
    Point kingPos = findKing(white);
    if (!kingPos.isValid())
        return false;

    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            Piece* p = board[y][x];
            if (p && p->isWhitePiece() != white)
            {
                if (p->isMoveLegal(Point(x, y), kingPos))
                {
                    char s = p->getSymbol();
                    bool needsPath =
                        (s == 'B' || s == 'b' ||
                            s == 'R' || s == 'r' ||
                            s == 'Q' || s == 'q');

                    if (!needsPath || isPathClear(Point(x, y), kingPos))
                        return true;
                }
            }
        }
    }

    return false;
}

bool Board::hasValidMove(bool white) const
{
    for (int y = 0; y < BOARD_SIZE; y++)
    {
        for (int x = 0; x < BOARD_SIZE; x++)
        {
            Piece* p = board[y][x];
            if (p && p->isWhitePiece() == white)
            {
                Point from(x, y);

                for (int ty = 0; ty < BOARD_SIZE; ty++)
                {
                    for (int tx = 0; tx < BOARD_SIZE; tx++)
                    {
                        Point to(tx, ty);

                        // Skip moving onto a square occupied by own piece
                        Piece* target = board[ty][tx];
                        if (target && target->isWhitePiece() == white)
                            continue;

                        char s = p->getSymbol();

                        // Sliding pieces need path-check (exclude King — it is not a sliding piece)
                        bool needsPath =
                            (s == 'B' || s == 'b' ||
                                s == 'R' || s == 'r' ||
                                s == 'Q' || s == 'q');

                        if (needsPath && !isPathClear(from, to))
                            continue;

                        // Pawn-specific legality (we don't have Board-aware isMoveLegal here,
                        // so replicate the relevant occupancy-aware pawn rules)
                        if (s == 'P' || s == 'p')
                        {
                            int dx = to.getX() - from.getX();
                            int dy = to.getY() - from.getY();
                            int dir = p->isWhitePiece() ? -1 : 1;

                            // Diagonal capture
                            if (std::abs(dx) == 1 && dy == dir)
                            {
                                if (!target)
                                    continue;
                            }
                            // Forward move
                            else if (dx == 0)
                            {
                                if (dy != dir && dy != 2 * dir)
                                    continue;

                                if (target)
                                    continue;

                                // Double step: check start row and mid-square empty
                                if (dy == 2 * dir)
                                {
                                    int startRow = p->isWhitePiece() ? 6 : 1;
                                    if (from.getY() != startRow)
                                        continue;

                                    int midY = from.getY() + dir;
                                    if (board[midY][from.getX()])
                                        continue;
                                }
                            }
                            else
                            {
                                continue;
                            }
                        }
                        else
                        {
                            // Non-pawn pieces: rely on piece-specific geometry check
                            if (!p->isMoveLegal(from, to))
                                continue;
                        }

                        // If this move doesn't leave the mover in check, it's a valid move
                        if (!wouldCauseSelfCheck(from, to))
                            return true;
                    }
                }
            }
        }
    }
    return false;
}


bool Board::isMate(bool white) const
{
    if (!isInCheck(white))
    {
        return false;
    }

    return (!hasValidMove(white));
}

bool Board::wouldCauseSelfCheck(const Point& from, const Point& to) const
{
    Board* self = const_cast<Board*>(this);

    Piece* captured = self->board[to.getY()][to.getX()];
    Piece* moving = self->board[from.getY()][from.getX()];

    Point originalPos = moving->getPosition();

    // simulate move
    self->board[to.getY()][to.getX()] = moving;
    self->board[from.getY()][from.getX()] = nullptr;
    moving->move(to);

    bool inCheck = self->isInCheck(moving->isWhitePiece());

    // undo move
    self->board[from.getY()][from.getX()] = moving;
    self->board[to.getY()][to.getX()] = captured;
    moving->move(originalPos);

    return inCheck;
}


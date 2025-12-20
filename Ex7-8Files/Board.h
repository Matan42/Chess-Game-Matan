#pragma once
#pragma once
#include "Point.h"
#include "Piece.h"

#define BOARD_SIZE 8    

/*
Board
Represents the chess board and manages the game state
Responsible for validating and executing moves
*/
class Board
{
private:
    Piece* board[BOARD_SIZE][BOARD_SIZE];   // 8x8 chess board
    bool whiteTurn;       // true = white's turn, false = black's turn

    // Helper methods (internal use only)
    bool isInsideBoard(const Point& p) const;
    bool isPathClear(const Point& from, const Point& to) const;
    bool wouldCauseSelfCheck(const Point& from, const Point& to) const;
    bool isInCheck(bool white) const;

    void clearBoard();

public:
    /*
    Constructor
    Initializes the board and places all pieces
    */
    Board();

    /*
    Destructor
    Responsible for freeing all allocated pieces
    */
    ~Board();

    /*
    Initializes the board with the starting chess position
    */
    void initBoard();

    /*
    Returns the piece at the given position (or nullptr if empty)
    */
    Piece* getPieceAt(const Point& p) const;

    /*
    Attempts to move a piece from 'from' to 'to'
    Returns a result code (0-8) according to the protocol
    */
    int movePiece(const Point& from, const Point& to);

    /*
    Returns true if it is currently white's turn
    */
    bool isWhiteTurn() const;
};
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
    Point findKing(bool whiteKing) const;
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

    // Check if the path is clear between two points
    bool isPathClear(const Point& from, const Point& to) const;

    /*
    Returns true if it is currently white's turn
    */
    bool isWhiteTurn() const;

    void movePieceRaw(const Point& from, const Point& to);

    // Just a function to switch the turn
    void switchTurn();

    //Function that checks if the king is in a check (Should be used after every move)
    bool isInCheck(bool white) const;

	// Checks if the player is in mate
    bool isMate(bool white) const;

	// Checks if the player has any valid moves left
    bool hasValidMove(bool white) const;

    // Change wouldCauseSelfCheck to const-correctness
    bool wouldCauseSelfCheck(const Point& from, const Point& to) const;
};
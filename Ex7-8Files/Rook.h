#pragma once

#include "Piece.h"
#include "Board.h"

class Rook : public Piece
{
public:

	// Constructors
	/*
	Constructor
	Initializes a rook chess piece

	Gets:
		const Point& position - initial position of the rook on the board
		bool isWhite - true if the rook is white, false if black

	Returns:
		void
	*/
	Rook(const Point& position, bool isWhite);

	// Methods
	/*
	isMoveLegal
	Checks if a move from one point to another is legal according to rook rules

	Rook movement rules:
	- Moves only horizontally or vertically
	- Cannot jump over other pieces
	- Cannot capture a piece of the same color
	- Destination must be inside the board

	Gets:
		const Point& from - source position
		const Point& to - destination position
		const Board& board - current game board

	Returns:
		bool - true if the move is legal, false otherwise
	*/
	virtual bool isMoveLegal(const Point& from,
		const Point& to,
		const Board& board) const override;
};

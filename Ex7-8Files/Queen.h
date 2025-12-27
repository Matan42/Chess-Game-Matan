#pragma once
#include "Piece.h"
#include <cmath>
class Queen : public Piece
{
public:
	// The constructor for the queen
    Queen(const Point& position, char symbol);

    // The basic part of is the move is leagal for this piece
    virtual bool isMoveLegal(const Point& from, const Point& to) const override;
};

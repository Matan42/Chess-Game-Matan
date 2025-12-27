#pragma once
#include "Piece.h"

class King : public Piece
{
public:
    // The constructor for the king
    King(const Point& position, char symbol);

    // The basic part of is the move is leagal for this piece
    virtual bool isMoveLegal(const Point& from, const Point& to) const override;
};

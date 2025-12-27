#pragma once
#include "Piece.h"

class Bishop : public Piece
{
public:
    // The constructor of the bishop
    Bishop(const Point& position, char symbol);

    // The basic part of is the move is leagal for this piece
    virtual bool isMoveLegal(const Point& from, const Point& to) const override;
};

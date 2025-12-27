#pragma once
#include "Piece.h"

class Pawn : public Piece
{
public:
    // the constructor for the pawn
    Pawn(const Point& position, char symbol);

    // The basic part of is the move is leagal for this piece
    virtual bool isMoveLegal(const Point& from, const Point& to) const override;
};

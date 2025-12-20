#pragma once
#include "Piece.h"

class Pawn : public Piece
{
public:
    Pawn(const Point& position, char symbol);

    virtual bool isMoveLegal(const Point& from, const Point& to) const override;
};

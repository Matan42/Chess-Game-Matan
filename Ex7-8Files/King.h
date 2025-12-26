#pragma once
#include "Piece.h"

class King : public Piece
{
public:
    King(const Point& position, char symbol);
    virtual bool isMoveLegal(const Point& from, const Point& to) const override;
};

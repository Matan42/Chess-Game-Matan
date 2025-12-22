#pragma once
#include "Piece.h"

class Knight : public Piece
{
public:
    Knight(const Point& position, char symbol);

    virtual bool isMoveLegal(const Point& from, const Point& to) const override;
};

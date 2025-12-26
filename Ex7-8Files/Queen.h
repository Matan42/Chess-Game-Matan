#pragma once
#include "Piece.h"
#include <cmath>
class Queen : public Piece
{
public:
    Queen(const Point& position, char symbol);

    virtual bool isMoveLegal(const Point& from, const Point& to) const override;
};

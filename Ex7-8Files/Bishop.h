#pragma once
#include "Piece.h"

class Bishop : public Piece
{
public:
    Bishop(const Point& position, char symbol);

    virtual bool isMoveLegal(const Point& from, const Point& to) const override;
};

#include "Point.h"

Point::Point()
{
	setX(0);
	setY(0);
}

Point::Point(int x, int y)
{
	setX(x);
	setY(y);

}

Point::Point(const Point& other)
{
	setX(other.getX());
	setY(other.getY());
}

int Point::getX() const
{
	return this->x;
}

int Point::getY() const
{
	return this->y;
}

void Point::setX(int x)
{
	if (x >= MIN_VALUE && x <= MAX_VALUE)
	{
		this->x = x;
	}
}

void Point::setY(int y)
{
	if (y >= MIN_VALUE && y <= MAX_VALUE)
	{
		this->y = y;
	}
}

Point Point::operator+(const Point& other) const
{
	return  Point(this->x + other.getX(), this->y + other.getY());
}

Point& Point::operator+=(const Point& other)
{
	this->x += other.getX();
	this->y += other.getY();
	return *this;
}


Point& Point::operator=(const Point& other)
{
	this->x = other.getX();
	this->y = other.getY();
	return *this;
}



bool Point::operator==(const Point& other) const
{
	return this->x == other.getX() && this->y == other.getY();
}


// Checking if the point is valid in the current situationd (Board[8][8] means all value between 0 - 7)
// Input: none
// Output: valid - true, otherwise - false 
bool Point::isValid() const
{
	return (this->x >= MIN_VALUE && this->x <= MAX_VALUE) && (this->y >= MIN_VALUE && this->y <= MAX_VALUE);
}
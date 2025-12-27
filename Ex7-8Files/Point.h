
#pragma once

// Constant values for the program
#define MIN_VALUE 0
#define MAX_VALUE 7

class Point
{
public:

	// Constructors
	/*
	Constructor initialize values to 0
	Gets:void
	Returns:void
	*/
	Point();

	/*
	Constructor
	Gets: int x, int y
	Returns:void
	*/
	Point(int x, int y);

	/*
	Copy Constructor
	Gets:Point& p
	Returns:void
	*/
	Point(const Point& other);



	// Operators
	/*
	operator +
	Gets:const Point& other
	Returns:Point
	*/
	Point operator+(const Point& other) const;

	/*
	operator +=
	Gets:const Point& other
	Returns:Point&
	// Warning can Create an ileagal point on the board (Taken care in isMoveLeagal and in the board it self)
	*/
	Point& operator+=(const Point& other);


	/*
	operator =
	Gets:const Point& other
	Returns:Point&
	*/
	Point& operator=(const Point& other);

	/*
	operator ==
	Gets:const Point& other
	Returns:bool if the point's values are eaual to current point values
	*/
	bool operator==(const Point& other) const;

	// Getters
	/*
	Get x
	Gets:void
	Returns:int x
	*/
	int getX() const;

	/*
	Get y
	Gets:void
	Returns:int y
	*/
	int getY() const;


	// Setters
	// All of then set one of the proprties 
	void setX(int x);

	void setY(int y);

	// Checking if the point is valid in the current situation (Board[8][8] means all value between 0 - 7)
	bool isValid() const;



private:
	int x;
	int y;


};

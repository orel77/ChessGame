#pragma once
#include <iostream>

class Error
{
public:
	virtual std::string whatIsWrong(char* errorCode) const = 0;
};

class TooLong : public Error
{
	virtual std::string whatIsWrong(char* errorCode) const;
};

class NotValidMove : public Error
{
	virtual std::string whatIsWrong(char* errorCode) const;
};

class NotStraightMove : public Error
{
	virtual std::string whatIsWrong(char* errorCode) const;
};

class NotDiagonalMove : public Error
{
	virtual std::string whatIsWrong(char* errorCode) const;
};

class ChessWillAppear : public Error
{
	virtual std::string whatIsWrong(char* errorCode) const;
};

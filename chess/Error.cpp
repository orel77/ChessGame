#include "Error.h"
#include "PipeUtils.h"

std::string TooLong::whatIsWrong(char* errorCode) const
{
	errorCode[0] = char(PipeUtils::PipeErrors::INVALID_ILLEGEAL_MOVEMENT);
	return std::string("distance for this piece is too long");
}

std::string NotValidMove::whatIsWrong(char* errorCode) const
{
	errorCode[0] = char(PipeUtils::PipeErrors::INVALID_DEST_NOT_FREE);
	return std::string("another piece in the way!");
}

std::string NotStraightMove::whatIsWrong(char* errorCode) const
{
	errorCode[0] = char(PipeUtils::PipeErrors::INVALID_ILLEGEAL_MOVEMENT);
	return std::string("not a straight movement!");
}

std::string NotDiagonalMove::whatIsWrong(char* errorCode) const
{
	errorCode[0] = char(PipeUtils::PipeErrors::INVALID_ILLEGEAL_MOVEMENT);
	return std::string("not a diagonl movement!");
}

std::string ChessWillAppear::whatIsWrong(char* errorCode) const
{
	errorCode[0] = char(PipeUtils::PipeErrors::INVALID_CHESS_WILL_APPEAR);
	return std::string("your king will be under chess!");
}

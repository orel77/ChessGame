#include "Piece.h"
#include "ChessUtils.h"
#include "PipeUtils.h"



Piece::Piece(const std::string& type, const std::string& name, const int maxSteps, const int row, const int col) 
	: _name(name), _type(type), _maxSteps(maxSteps), _col(col), _row(row)
{
}
Piece::~Piece() {

}
const std::string& Piece::GetName() const {
	return _name;
}
const std::string& Piece::GetType() const {
	return _type;
}
const int Piece::GetMaxSteps() const
{
	return _maxSteps;
}
const int Piece::GetRow() const
{
	return _row;
}
const int Piece::GetCol() const
{
	return _col;
}
void Piece::SetName(const std::string& name) {
	_name = name;
}
void Piece::SetType(const std::string& type) {
	_type = type;
}
void Piece::SetRow(const int row)
{
	_row = row;
}
void Piece::SetCol(const int col)
{
	_col = col;
}

bool Piece::Move(const int srcRow, const int srcCol, const int dstRow, const int dstCol, char* errorCode)
{
	Piece* otherKing = nullptr;
	bool validMove = false;
	try
	{
		if (tolower(this->GetType()[0]) == 'r' || tolower(this->GetType()[0]) == 'p') //for pieces who only move straight
		{
			validMove = ChessUtils::isValidStraightMove(srcRow, srcCol, dstRow, dstCol, this);
		}
		else if (tolower(this->GetType()[0]) == 'n') //for pieces who only move diagonally
		{
			validMove = ChessUtils::isValidKnightMove(srcRow, srcCol, dstRow, dstCol, this);
		}
		else if (tolower(this->GetType()[0]) == 'b') //for pieces who only move diagonally
		{
			validMove = ChessUtils::isValidDiagonalMove(srcRow, srcCol, dstRow, dstCol, this);
		}

		else //for piecec who can move both diagonally and straight
		{
			validMove = ChessUtils::isValidStraightMove(srcRow, srcCol, dstRow, dstCol, this) || ChessUtils::isValidDiagonalMove(srcRow, srcCol, dstRow, dstCol, this);
		}
	}
	catch (const Error& e)
	{
		std::cout << e.whatIsWrong(errorCode) << std::endl;
		return false;
	}

	//checking if our move has put chess on the oppent's king.
	if (islower(_type[0]))
	{
		otherKing = Board::_whiteKing;
	}
	else
	{
		otherKing = Board::_blackKing;
	}
	switch (validMove)
	{
	case true:
		ChessUtils::changeSquare(this, srcRow, srcCol, dstRow, dstCol);
		if (ChessUtils::isChessNow(otherKing))
		{
			errorCode[0] = char(PipeUtils::PipeErrors::VALID_CHESS);
		}
		else
		{
			errorCode[0] = char(PipeUtils::PipeErrors::VALID_NOT_CHESS);
		}
		
		return true;
	case false:
		errorCode[0] = char(PipeUtils::PipeErrors::INVALID_ILLEGEAL_MOVEMENT);
		std::cout << "cannot move this way!" << std::endl;
		return false;
	default:
		break;
	}
}
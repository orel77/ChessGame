#include "Queen.h"

Queen::Queen(const std::string& type, const std::string& name, const int row, const int col) : Piece(type, name, 8, row, col) 
{

}
Queen::~Queen() 
{

}

bool Queen::Move(const int srcRow, const int srcCol, const int dstRow, const int dstCol, char* errorCode)
{
	return Piece::Move(srcRow, srcCol, dstRow, dstCol, errorCode);
}
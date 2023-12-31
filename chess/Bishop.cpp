#include "Bishop.h"

Bishop::Bishop(const std::string& type, const std::string& name, const int row, const int col) : Piece(type, name, 8, row, col) 
{
}
Bishop::~Bishop() 
{

}

bool Bishop::Move(const int srcRow, const int srcCol, const int dstRow, const int dstCol, char* errorCode)
{
	return Piece::Move(srcRow, srcCol, dstRow, dstCol, errorCode);
}
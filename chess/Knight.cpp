#include "Knight.h"

Knight::Knight(const std::string& type, const std::string& name, const int row, const int col) : Piece(type, name, 2,  row, col){

}

Knight::~Knight() {

}

bool Knight::Move(const int srcRow, const int srcCol, const int dstRow, const int dstCol, char* errorCode) {
	return Piece::Move(srcRow, srcCol, dstRow, dstCol, errorCode);
}
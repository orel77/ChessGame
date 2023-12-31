#include "Rook.h"
#define A 97

Rook::Rook(const std::string& type, const std::string& name, const int row, const int col) : Piece(type, name, 9, row, col) {

}
Rook::~Rook() {

}

bool Rook::Move(const int srcRow, const int srcCol, const int dstRow, const int dstCol, char* errorCode){
	return Piece::Move(srcRow, srcCol, dstRow, dstCol, errorCode);
}
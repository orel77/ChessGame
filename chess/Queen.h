#pragma once
#include "Piece.h"
#include "ChessUtils.h"


class Queen : public Piece
{
public:
	Queen(const std::string& type, const std::string& name, const int row, const int col);
	~Queen();
	bool Move(const int srcRow, const int srcCol, const int dstRow, const int dstCol, char* errorCode) override;
};

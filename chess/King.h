#pragma once
#include "Piece.h"
#include "ChessUtils.h"


class King : public Piece 
{
public:
	King(const std::string& type, const std::string& name, const int row, const int col);
	~King();
	bool Move(const int srcRow, const int srcCol, const int dstRow, const int dstCol, char* errorCode) override;
};

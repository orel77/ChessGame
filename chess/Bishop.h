#pragma once
#include "Piece.h"
#include "ChessUtils.h"


class Bishop : public Piece 
{

public:
	Bishop(const std::string& type, const std::string& name, const int row, const int col);
	~Bishop();
	bool Move(const int srcRow, const int srcCol, const int dstRow, const int dstCol, char* errorCode) override;
};

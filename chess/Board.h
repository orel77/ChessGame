#pragma once
#include "Piece.h"
#include <iostream>
#define LENGTH_OF_CHESS_BOARD 8

class Board
{
public:
	static Piece* _board[LENGTH_OF_CHESS_BOARD][LENGTH_OF_CHESS_BOARD];
	static Piece* _whiteKing;
	static Piece* _blackKing;

	Board();
	~Board();

	void PrintBoard() const;
};

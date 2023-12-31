#pragma once
#include "Piece.h"
#include <iostream>
#define LENGTH_OF_CHESS_BOARD 8

class Board
{
public:
	static Piece* board[LENGTH_OF_CHESS_BOARD][LENGTH_OF_CHESS_BOARD];
	static Piece* whiteKing;
	static Piece* blackKing;

	Board();
	~Board();

	void PrintBoard() const;
};

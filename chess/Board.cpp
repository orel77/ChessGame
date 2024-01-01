#include "Board.h"
#include "Rook.h"
#include "King.h"
#include "Queen.h"
#include "Bishop.h"
#include "Pawn.h"
#include "Knight.h"

#include <Windows.h>

#define MAX_STEPS_FOR_ROOK 8

Piece* Board::_board[LENGTH_OF_CHESS_BOARD][LENGTH_OF_CHESS_BOARD];
Piece* Board::_whiteKing;
Piece* Board::_blackKing;


Board::Board() {
	for (int i = 0; i < LENGTH_OF_CHESS_BOARD; i++) {
		for (int j = 0; j < LENGTH_OF_CHESS_BOARD; j++) {
			switch (i)
			{
			case 0:
				switch (j)
				{
				case 0:
					_board[i][j] = new Rook("R", "Rook", i, j);
					break;
				case 1:
					_board[i][j] = new Knight("N", "Knight", i, j);
					break;
				case 2:
					_board[i][j] = new Bishop("B", "Bishop", i, j);
					break;
				case 3:
					_board[i][j] = new Queen("Q", "Queen", i, j);
					break;
				case 4:
					_board[i][j] = new King("K", "King", i, j);
					_whiteKing = _board[i][j];
					break;
				case 5:
					_board[i][j] = new Bishop("B", "Bishop", i, j);
					break;
				case 6:
					_board[i][j] = new Knight("N", "Knight", i, j);
					break;
				case 7:
					_board[i][j] = new Rook("R", "Rook", i, j);
					break;
				default:
					break;
				}
				break;
			case 1:
				_board[i][j] = new Pawn("P", "Pawn", i, j);
				break;
			case 6:
				_board[i][j] = new Pawn("p", "Pawn", i, j);
				break;
			case 7:
				switch (j)
				{
				case 0:
					_board[i][j] = new Rook("r", "Rook", i, j);
					break;
				case 1:
					_board[i][j] = new Knight("n", "Knight", i, j);
					break;
				case 2:
					_board[i][j] = new Bishop("b", "Bishop", i, j);
					break;
				case 3:
					_board[i][j] = new Queen("q", "Queen", i, j);
					break;
				case 4:
					_board[i][j] = new King("k", "King", i, j);
					_blackKing = _board[i][j];
					break;
				case 5:
					_board[i][j] = new Bishop("b", "Bishop", i, j);
					break;
				case 6:
					_board[i][j] = new Knight("n", "Knight", i, j);
					break;
				case 7:
					_board[i][j] = new Rook("r", "Rook", i, j);
					break;
				default:
					break;
				}
				break;
			default:
				_board[i][j] = nullptr;
				break;
			}
		}
	}
}
Board::~Board() {

}

void Board::PrintBoard() const {
	for (int i = 0; i < LENGTH_OF_CHESS_BOARD; i++) {
		for (int j = 0; j < LENGTH_OF_CHESS_BOARD; j++) {
			if (!_board[i][j]) {
				SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 8);
				std::cout << "X ";
				SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
			}
			else {
				if (islower(_board[i][j]->GetType()[0]))
				{
					SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 6);
				}
				else
				{
					SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 15);
				}
				std::cout << _board[i][j]->GetType() << " ";
				SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
			}
		}

		std::cout << std::endl;
	}
}
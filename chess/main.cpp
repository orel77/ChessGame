
#include "Board.h"
#include "Pipe.h"
#include <thread>
#include "ChessUtils.h"
#include <iostream>
#include "PipeUtils.h"

void main() {
	std::string positionFromGraphics;
	int srcRow;
	int srcCol;
	int dstRow;
	int dstCol;
	Board _board;
	bool turn = false;
	const char* chessGraphicsExe = "chessGraphics.exe";
	char compressedBoard[BOARD_LENGTH*BOARD_LENGTH + 2] = { 0 };
	Pipe p;
	char* errorCode = new char[2];
	errorCode[0] = '\0';
	errorCode[1] = '\0';

	PipeUtils::InstantiatePipe(p);

	_board.PrintBoard();
	if (turn) {
		p.sendMessageToGraphics(ChessUtils::CompreseBoard(compressedBoard, '1'));
	}
	else {
		p.sendMessageToGraphics(ChessUtils::CompreseBoard(compressedBoard, '0'));
	}

	std::cout << "Please choose one of your pieces (white pieces only!)" << std::endl;

	positionFromGraphics = p.getMessageFromGraphics();
	ChessUtils::GetSrcInputAndDstInputAndParseMsg(positionFromGraphics, srcRow, srcCol, dstRow, dstCol);

	while (!Board::_board[srcRow][srcCol] || ChessUtils::CheckIfChosenPieceIsWhiteOrBlack(srcRow, srcCol)) {
		errorCode[0] = char(PipeUtils::PipeErrors::INVALID_NOT_YOUR_PLAYER);
		std::cout << "Please choose one of your pieces (white pieces only!)" << std::endl;

		p.sendMessageToGraphics(errorCode);

		positionFromGraphics = p.getMessageFromGraphics();
		ChessUtils::GetSrcInputAndDstInputAndParseMsg(positionFromGraphics, srcRow, srcCol, dstRow, dstCol);
	}

<<<<<<< HEAD
=======

>>>>>>> f5208bb3f25b584acc4be4d7dda82e67175788ff
	while (true) {

		if (Board::_board[srcRow][srcCol])
		{
			if (ChessUtils::CheckIfChosenPieceIsWhiteOrBlack(srcRow, srcCol) != turn)
			{
				std::cout << "PLEASE DON'T CHOOSE YOU OPPONENT PIECES!!!" << std::endl;
				std::cout << "Try again as the same player." << std::endl;
				errorCode[0] = char(PipeUtils::PipeErrors::INVALID_NOT_YOUR_PLAYER);
				p.sendMessageToGraphics(errorCode);
			}
			else
			{
				if (Board::_board[srcRow][srcCol]->Move(srcRow, srcCol, dstRow, dstCol, errorCode))
				{
					turn = !turn;
				}
				else
				{
					std::cout << "Try again as the same player." << std::endl;
					errorCode[0] = char(PipeUtils::PipeErrors::INVALID_ILLEGEAL_MOVEMENT);
				}
				p.sendMessageToGraphics(errorCode);
				_board.PrintBoard();
			}
		}
		else
		{
			std::cout << "PLACE IS EMPTY!!!" << std::endl;
			std::cout << "Try again as the same player." << std::endl;
			errorCode[0] = char(PipeUtils::PipeErrors::INVALID_NOT_YOUR_PLAYER);
			p.sendMessageToGraphics(errorCode);
		}
		if (turn)
		{
			std::cout << "Black's turn now." << std::endl;
		}
		else
		{
			std::cout << "White's turn now." << std::endl;
		}

		positionFromGraphics = p.getMessageFromGraphics();
		ChessUtils::GetSrcInputAndDstInputAndParseMsg(positionFromGraphics, srcRow, srcCol, dstRow, dstCol);
	}

	std::cout << p.GetHpipe() << std::endl;
	std::cout << p.GetHpipe() << std::endl;
	std::cout << p.GetHpipe() << std::endl;

<<<<<<< HEAD
=======

>>>>>>> f5208bb3f25b584acc4be4d7dda82e67175788ff
	while (true) 
	{
		if (Board::_board[srcRow][srcCol])
		{
			if (ChessUtils::CheckIfChosenPieceIsWhiteOrBlack(srcRow, srcCol) != turn)
			{
				std::cout << "PLEASE DON'T CHOOSE YOU OPPONENT PIECES!!!" << std::endl;
				std::cout << "Try again as the same player." << std::endl;
				*errorCode = char(PipeUtils::PipeErrors::INVALID_NOT_YOUR_PLAYER);
			}
			else
			{
				if (Board::_board[srcRow][srcCol]->Move(srcRow, srcCol, dstRow, dstCol, errorCode))
				{
					turn = !turn;
				}
				else
				{
					std::cout << "Try again as the same player." << std::endl;
				}
				_board.PrintBoard();
			}
		}
		else 
		{
			std::cout << "PLACE IS EMPTY!!!" << std::endl;
			std::cout << "Try again as the same player." << std::endl;
			*errorCode = char(PipeUtils::PipeErrors::INVALID_ILLEGEAL_MOVEMENT);
		}
		if (turn)
		{
			std::cout << "Black's turn now." << std::endl;
		}
		else
		{
			std::cout << "White's turn now." << std::endl;
		}
		p.sendMessageToGraphics(errorCode);

		ChessUtils::GetSrcInputAndDstInputAndParseMsg(positionFromGraphics, srcRow, srcCol, dstRow, dstCol);
	}
}
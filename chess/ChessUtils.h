#pragma once
#include "Board.h"
#include "Error.h"
#include <iostream>

#define A_IN_ASCII 97
#define ONE_IN_ASCII 49
#define BOARD_LENGTH 8

class ChessUtils
{
public:
	//function to check if a staright move is valid or not
	static bool isValidStraightMove(const int srcRow, const int srcCol, const int destRow, const int destCol, Piece* piece)
	{
		Piece* destPiece = nullptr;
		Piece* myKing = Board::_whiteKing;
		//checking if distance is too long for this piece
		if (piece->GetMaxSteps() < std::abs(srcRow - destRow) || piece->GetMaxSteps() < std::abs(srcCol - destCol))
		{
			throw TooLong();
		}
		if (srcRow == destRow) //checking if moving horizontaly
		{
			if (srcCol < destCol) //checking if moving rightwards --->
			{
				for (int i =srcCol + 1; i < destCol; i++)
				{
					if (Board::_board[srcRow][i] != nullptr) //checking if there is any piece in the way
					{
						throw NotValidMove();
					}
				}
			}
			else if (srcCol > destCol) //checking if moving leftwards <---
			{
				for (int i = srcCol - 1; i > destCol; i--)
				{
					if (Board::_board[srcRow][i] != nullptr) //checking if there is any piece in the way
					{
						throw NotValidMove();
					}
				}
			}
		}
		else if (srcCol == destCol) //checking if moving vertically
		{
			if (srcRow < destRow) //checking if moving downwards
			{
				for (int i = srcRow + 1; i < destRow; i++)
				{
					if (Board::_board[i][srcCol] != nullptr) //checking if there is any piece in the way
					{
						throw NotValidMove();
					}
				}
			}
			else if (srcRow > destRow) //checking if moving upwards
			{
				for (int i = srcRow - 1; i > destRow; i--)
				{
					if (Board::_board[i][srcCol] != nullptr) //checking if there is any piece in the way
					{
						throw NotValidMove();
					}
				}
			}
		}
		else //checking if moving straight at all
		{
			return false;
		}
		if (Board::_board[destRow][destCol] != nullptr)
		{
			destPiece = Board::_board[destRow][destCol];
			if (islower(destPiece->GetType()[0]) == islower(piece->GetType()[0])) //checking if there is piece from the same team in the dst position
			{
				throw NotValidMove();
			}
		}
		//checking if there will be a check on our king if we will move as we are supposed to, bu moving and then finding out if there's a check- and if there is, we are going backwards and not doing this move
		if (islower(piece->GetType()[0]))
		{
			myKing = Board::_blackKing;
		}
		changeSquare(piece, srcRow, srcCol, destRow, destCol);
		if (isChessNow(myKing))
		{
			changeSquare(piece, destRow, destCol, srcRow, srcCol);
			Board::_board[destRow][destCol] = destPiece;
			throw ChessWillAppear();
		}
		else
		{
			//deleting piece in the dst position because we ate it (already checked if its not a piece from the same team)
			delete destPiece;
			changeSquare(piece, destRow, destCol, srcRow, srcCol);
		}
		return true;
	}

	static bool isValidDiagonalMove(const int srcRow, const int srcCol, const int destRow, const int destCol, Piece* piece)
	{
		Piece* destPiece = nullptr;
		Piece* myKing = Board::_whiteKing;
		//checking if distance is too long for this piece
		if (piece->GetMaxSteps() < std::abs(srcRow - destRow) || piece->GetMaxSteps() < std::abs(srcCol - destCol))
		{
			throw TooLong();
		}
		if (std::abs(srcRow - destRow) == std::abs(srcCol - destCol)) {
			if (destRow > srcRow) {
				if (destCol > srcCol) {
					for (int i = srcRow + 1; i < destRow; i++) { //going down and right
						if (Board::_board[i][srcCol + i - srcRow] != nullptr) { //checking if there is any piece in the way
							throw NotValidMove();
						}
					}
				}
				else {
					for (int i = srcRow + 1; i < destRow; i++) { //going down and left
						if (Board::_board[i][srcCol - i + srcRow] != nullptr) { //checking if there is any piece in the way
							throw NotValidMove();
						}
					}
				}
			}
			else {
				if (destCol > srcCol) {
					for (int i = srcRow - 1; i > destRow; i--) { //going up and right
						if (Board::_board[i][srcCol - i + srcRow] != nullptr) { //checking if there is any piece in the way
							throw NotValidMove();
						}
					}
				}
				else {
					for (int i = srcRow - 1; i > destRow; i--) { //going up and left
						if (Board::_board[i][srcCol + i - srcRow] != nullptr) { //checking if there is any piece in the way
							throw NotValidMove();
						}
					}
				}
			}
		}
		else { //checking if moving diagonally at all
			return false;
		}
		if (Board::_board[destRow][destCol] != nullptr)
		{
			destPiece = Board::_board[destRow][destCol];
			if (islower(destPiece->GetType()[0]) == islower(piece->GetType()[0])) //checking if there is piece from the same team in the dst position
			{
				throw NotValidMove();
			}
		}
		//checking if there will be a chess on our king if we will move as we are supposed to, bu moving and then finding out if there's a chess- and if there is, we are going backwards and not doing this move
		if (islower(piece->GetType()[0]))
		{
			myKing = Board::_blackKing;
		}
		changeSquare(piece, srcRow, srcCol, destRow, destCol);
		if (isChessNow(myKing))
		{
			changeSquare(piece, destRow, destCol, srcRow, srcCol);
			Board::_board[destRow][destCol] = destPiece;
			throw ChessWillAppear();
		}
		else
		{
			//deleting piece in the dst position because we ate it (already checked if its not a piece from the same team)
			delete destPiece;
			changeSquare(piece, destRow, destCol, srcRow, srcCol);
		}
		return true;
	}

	static bool isValidKnightMove(const int srcRow, const int srcCol, const int destRow, const int destCol, Piece* piece) {
		if (piece->GetMaxSteps() < std::abs(srcRow - destRow) || piece->GetMaxSteps() < std::abs(srcCol - destCol)) {
			throw TooLong();
		}
		if (std::abs(srcRow - destRow) + std::abs(srcCol - destCol) == 3) {
			if (Board::_board[destRow][destCol] != nullptr)
			{
				if ((islower(Board::_board[destRow][destCol]->GetType()[0]) && islower(Board::_board[srcRow][srcCol]->GetType()[0])) || (!islower(Board::_board[destRow][destCol]->GetType()[0]) && !islower(Board::_board[srcRow][srcCol]->GetType()[0]))) {
					throw NotValidMove();
				}
				else {
					delete Board::_board[destRow][destCol];
					return true;
				}
			}
			else {
				return true;
			}
		}
		else {
			return false;
		}

	}

	//checking if the move is a straight line
	static bool isStraightMove(const int srcRow, const int srcCol, const int destRow, const int destCol)
	{
		return (srcRow == destRow || srcCol == destCol);
	}

	//checking if the move is a diagonal line
	static bool isDiagonalMove(const int srcRow, const int srcCol, const int destRow, const int destCol)
	{
		return (std::abs(srcRow - destRow) == std::abs(srcCol - destCol));
	}

	//checking if there a check on the king in straight lines
	static bool isStraightCheck(const int row, const int col, const char type)
	{

		int currRow = row + 1;
		for (int i = 0; i < 2; i++)
		{
			while (currRow < LENGTH_OF_CHESS_BOARD && currRow >= 0) //going over each row
			{
				if (Board::_board[currRow][col] != nullptr)
				{
					if (islower(Board::_board[currRow][col]->GetType()[0]) == islower(type))
					{
						currRow = LENGTH_OF_CHESS_BOARD + 1; //to exit the loop if we found a piece from the same team on the way
					}
					if (currRow != LENGTH_OF_CHESS_BOARD + 1)
					{
						if (islower(Board::_board[currRow][col]->GetType()[0]) != islower(type) && std::abs(currRow - row) <= Board::_board[currRow][col]->GetMaxSteps())
						{
							return true; //there's a check on this player's king!
						}
					}
				}
				if (i == 0)
				{
					currRow++;
				}
				else
				{
					currRow--;
				}
				
			}
			currRow = row - 1;
		}

		int currCol = col + 1;
		for (int i = 0; i < 2; i++)
		{
			while (currCol < LENGTH_OF_CHESS_BOARD && currCol >= 0) //going over each col
			{
				if (Board::_board[row][currCol] != nullptr)
				{
					if (islower(Board::_board[row][currCol]->GetType()[0]) == islower(type) && (Board::_board[row][currCol]->GetType()[0]) != type)
					{
						currCol = LENGTH_OF_CHESS_BOARD + 1; //to exit the loop if we found a piece from the same team on the way
					}
					if (currCol != LENGTH_OF_CHESS_BOARD + 1)
					{
						if (islower(Board::_board[row][currCol]->GetType()[0]) != islower(type) && std::abs(currCol - col) <= Board::_board[row][currCol]->GetMaxSteps())
						{
							return true; //there's a check on this player's king!
						}
					}
				}
				if (i == 0)
				{
					currCol++;
				}
				else
				{
					currCol--;
				}
			}
			currCol = col - 1;
		}

		return false;
	}

	static bool isDiagonalCheck(const int row, const int col, const char type)
	{
		int currRow = row + 1;
		int currCol = col + 1;
		for (int i = 0; i < 4; i++)
		{
			while (currRow < LENGTH_OF_CHESS_BOARD && currRow >= 0 && currCol < LENGTH_OF_CHESS_BOARD && currCol >= 0)
			{
				if (Board::_board[currRow][currCol] != nullptr)
				{
					if (islower(Board::_board[currRow][currCol]->GetType()[0]) == islower(type) && (Board::_board[currRow][currCol]->GetType()[0]) != type)
					{
						currRow = LENGTH_OF_CHESS_BOARD + 1; //to exit the loop
					}
					if (currRow != LENGTH_OF_CHESS_BOARD + 1)
					{
						if (islower(Board::_board[currRow][currCol]->GetType()[0]) != islower(type) && std::abs(currRow - row) <= Board::_board[currRow][currCol]->GetMaxSteps())
						{
							return true;
						}
					}
				}
				switch (i)
				{
				case 0: //diagonal up and right
					currRow++;
					currCol++;
					break;
				case 1: //diagonal up and left
					currRow++;
					currCol--;
					break;
				case 2: //diagonal down and right
					currRow--;
					currCol++;
					break;
				case 3: //diagonal down and left
					currRow--;
					currCol--;
					break;
				}

			}
			switch (i)
			{
			case 0: //moving to diagonal up and left
				currRow = row + 1;
				currCol = col - 1;
				break;
			case 1: //moving to diagonal down and right
				currRow = row - 1;;
				currCol = col + 1;
				break;
			case 2: //moving to diagonal down and left
				currRow = row - 1;;
				currCol = col - 1;
				break;
			case 3: 
				break;
			}
		}


		return false;

	}

	static bool isKnightCheck(const int row, const int col, const char type)
	{
		//check every 8 legal knight move
		if (Board::_board[row + 2][col + 1] != nullptr && tolower(Board::_board[row + 2][col + 1]->GetType()[0]) == 'n' && islower(Board::_board[row + 2][col + 1]->GetType()[0]) != islower(type))
		{
			return true;
		}
		if (Board::_board[row + 2][col - 1] != nullptr && tolower(Board::_board[row + 2][col - 1]->GetType()[0]) == 'n' && islower(Board::_board[row + 2][col - 1]->GetType()[0]) != islower(type))
		{
			return true;
		}
		if (Board::_board[row - 2][col + 1] != nullptr && tolower(Board::_board[row - 2][col + 1]->GetType()[0]) == 'n' && islower(Board::_board[row - 2][col + 1]->GetType()[0]) != islower(type))
		{
			return true;
		}
		if (Board::_board[row - 2][col - 1] != nullptr && tolower(Board::_board[row - 2][col - 1]->GetType()[0]) == 'n' && islower(Board::_board[row - 2][col - 1]->GetType()[0]) != islower(type))
		{
			return true;
		}
		if (Board::_board[row + 1][col + 2] != nullptr && tolower(Board::_board[row + 1][col + 2]->GetType()[0]) == 'n' && islower(Board::_board[row + 1][col + 2]->GetType()[0]) != islower(type))
		{
			return true;
		}
		if (Board::_board[row + 1][col - 2] != nullptr && tolower(Board::_board[row + 1][col - 2]->GetType()[0]) == 'n' && islower(Board::_board[row + 1][col - 2]->GetType()[0]) != islower(type))
		{
			return true;
		}
		if (Board::_board[row - 1][col + 2] != nullptr && tolower(Board::_board[row - 1][col + 2]->GetType()[0]) == 'n' && islower(Board::_board[row - 1][col + 2]->GetType()[0]) != islower(type))
		{
			return true;
		}
		if (Board::_board[row - 1][col - 2] != nullptr && tolower(Board::_board[row - 1][col - 2]->GetType()[0]) == 'n' && islower(Board::_board[row - 1][col - 2]->GetType()[0]) != islower(type))
		{
			return true;
		}
		return false;
	}

	//checking if there will be check on the king if we will put it in the parameters that we will get
	static bool willBeCheck(const int row, const int col, const char type)
	{
		if (ChessUtils::isStraightCheck(row, col, type) || ChessUtils::isDiagonalCheck(row, col, type) || ChessUtils::isKnightCheck(row, col, type))
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	//checking if there is a check on the king where he is right now
	static bool isChessNow(Piece* king)
	{
		return willBeCheck(king->GetRow(), king->GetCol(), king->GetType()[0]);
	}
	//checking if the piece in the chosen position has an upper case or lower case type, which determine if it is black or white
	static bool CheckIfChosenPieceIsWhiteOrBlack(const int row, const int col) 
	{
		return islower(Board::_board[row][col]->GetType()[0]);
	}

	static void GetSrcInputAndDstInputAndParseMsg(std::string& positionFromGraphics, int& srcRow, int& colSrc, int& destRow, int& destCol) {
		srcRow = 7-(int(positionFromGraphics[1]) - ONE_IN_ASCII);
		colSrc = int(positionFromGraphics[0]) - A_IN_ASCII;
		destRow = 7-(int(positionFromGraphics[3]) - ONE_IN_ASCII);
		destCol = int(positionFromGraphics[2]) - A_IN_ASCII;
	}

	static char* CompreseBoard(char* compresedBoard, char turn) {
		int counter = 0;

		for (int i = 0; i < BOARD_LENGTH; i++) {
			for (int j = 0; j < BOARD_LENGTH; j++) {
				if (Board::_board[i][j])
				{
					compresedBoard[counter] = Board::_board[i][j]->GetType()[0];
				}
				else {
					compresedBoard[counter] = '#';
				}

				counter++;


			}
		}
		compresedBoard[counter] = turn;

		return compresedBoard;
	}

	static void changeSquare(Piece* piece, const int srcRow, const int srcCol, const int dstRow, const int dstCol)
	{
		Board::_board[dstRow][dstCol] = Board::_board[srcRow][srcCol];
		Board::_board[srcRow][srcCol] = nullptr;
		piece->SetRow(dstRow);
		piece->SetCol(dstCol);
	}
};
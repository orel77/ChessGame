#include "Pawn.h"
#include "PipeUtils.h"

Pawn::Pawn(const std::string& type, const std::string& name, const int row, const int col) : Piece(type, name, 2, row, col)
{

}
Pawn::~Pawn() {

}

bool Pawn::Move(const int srcRow, const int srcCol, const int dstRow, const int dstCol, char* errorCode)
{
    // Check if the pawn is moving in the correct direction based on its color.
    if ((islower(this->GetType()[0]) == true && dstRow >= srcRow) || (islower(this->GetType()[0]) == false && dstRow <= srcRow))
    {
        std::cout << "NOT A VALID MOVEMENT!!!! Pawn cannot move backwards." << std::endl;
        errorCode[0] = char(PipeUtils::PipeErrors::INVALID_ILLEGEAL_MOVEMENT);
        return false;
    }

    // Check if the destination square is occupied and the pawn is not moving forward.
    if (Board::_board[dstRow][dstCol] != nullptr && srcCol == dstCol)
    {
        std::cout << "NOT A VALID MOVEMENT!!!! Pawn cannot capture forward." << std::endl;
        errorCode[0] = char(PipeUtils::PipeErrors::INVALID_ILLEGEAL_MOVEMENT);
        return false;
    }

    // Check if the pawn is capturing diagonally only if it's eating and update the _board accordingly.
    if (std::abs(dstCol - srcCol) == 1 && std::abs(dstRow - srcRow) == 1 && Board::_board[dstRow][dstCol] != nullptr)
    {
        // Delete the captured piece and move the pawn to the destination.
        delete Board::_board[dstRow][dstCol];
        ChessUtils::changeSquare(this, srcRow, srcCol, dstRow, dstCol);
        errorCode[0] = char(PipeUtils::PipeErrors::VALID_NOT_CHESS);
        return true;
    }
    else
    {
        // If the standard pawn move is valid, update the maximum allowed steps.
        if (Piece::Move(srcRow, srcCol, dstRow, dstCol, errorCode))
        {
            _maxSteps = 1;
            errorCode[0] = char(PipeUtils::PipeErrors::VALID_NOT_CHESS);
            return true;
        }
        else
        {
            return false;
        }
    }
}
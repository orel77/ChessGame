#include "King.h"
#include "PipeUtils.h"

King::King(const std::string& type, const std::string& name, const int row, const int col) : Piece(type, name, 1, row, col) 
{

}
King::~King() {

}

bool King::Move(const int srcRow, const int srcCol, const int dstRow, const int dstCol, char* errorCode)
{
    // Check if moving the king will result in chess.
    if (ChessUtils::willBeCheck(dstRow, dstCol, this->GetType()[0]))
    {
        errorCode[0] = char(PipeUtils::PipeErrors::INVALID_CHESS_WILL_APPEAR);
        std::cout << "NOT A VALID MOVEMENT!!!! There will be a check on your king!" << std::endl;
        return false;
    }
    // Check if the destination is occupied by a friendly rook, and if the movement is a valid castling move.
    else if (Board::_board[dstRow][dstCol] && tolower(Board::_board[dstRow][dstCol]->GetType()[0]) == 'r' && islower(Board::_board[dstRow][dstCol]->GetType()[0]) == islower(this->GetType()[0]))
    {
        if (srcRow == dstRow && srcCol == 4)
        {
            if (dstCol == 7 || dstCol == 0)
            {
                if (srcRow == 0 || srcRow == 7)
                {
                    // Check if the king is moving to the right (kingside castling).
                    if (dstCol == 7)
                    {
                        for (int i = srcCol + 1; i < dstCol; i++)
                        {
                            // Check if the squares between the king and rook are empty.
                            if (Board::_board[srcRow][i] != nullptr)
                            {
                                errorCode[0] = char(PipeUtils::PipeErrors::INVALID_DEST_NOT_FREE);
                                return false;
                            }
                        }
                        // Perform kingside castling.
                        Board::_board[srcRow][6] = this;
                        Board::_board[srcRow][5] = Board::_board[dstRow][dstCol];
                    }
                    // Check if the king is moving to the left (queenside castling).
                    else
                    {
                        for (int i = srcCol; i > dstCol; i--)
                        {
                            // Check if the squares between the king and rook are empty.
                            if (Board::_board[srcRow][i] != nullptr)
                            {
                                errorCode[0] = char(PipeUtils::PipeErrors::INVALID_DEST_NOT_FREE);
                                return false;
                            }
                        }
                        // Perform queenside castling.
                        Board::_board[srcRow][2] = this;
                        Board::_board[srcRow][3] = Board::_board[dstRow][dstCol];
                    }
                    // Clear the original positions of the king and rook.
                    Board::_board[srcRow][srcCol] = nullptr;
                    Board::_board[dstRow][dstCol] = nullptr;
                    errorCode[0] = char(PipeUtils::PipeErrors::VALID_NOT_CHESS);
                    return true;
                }
            }
        }
        // The movement is not a valid castling move.
        errorCode[0] = char(PipeUtils::PipeErrors::INVALID_ILLEGEAL_MOVEMENT);
        return false;
    }
    // If the move is regular, call the base class Move function.
    else
    {
        return Piece::Move(srcRow, srcCol, dstRow, dstCol, errorCode);
    }
}
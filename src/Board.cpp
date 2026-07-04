#include "Board.h"

Board::Board()
{
    Reset();
}

void Board::Reset()
{
    // Clear board
    for (auto& row : board)
    {
        for (auto& piece : row)
        {
            piece = Piece();
        }
    }

    // Black pieces (top)
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            if ((row + col) % 2 == 1)
            {
                board[row][col] = Piece(PieceType::Black);
            }
        }
    }

    // Red pieces (bottom)
    for (int row = 5; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            if ((row + col) % 2 == 1)
            {
                board[row][col] = Piece(PieceType::Red);
            }
        }
    }
}

void Board::Draw() const
{
    DrawBoard();
    DrawPieces();
}

Piece Board::GetPiece(int row, int col) const
{
    return board[row][col];
}

void Board::SetPiece(int row, int col, const Piece& piece)
{
    board[row][col] = piece;
}

bool Board::IsInside(int row, int col) const
{
    return row >= 0 &&
           row < SIZE &&
           col >= 0 &&
           col < SIZE;
}

void Board::DrawBoard() const
{
    Color light = {240, 217, 181, 255};
    Color dark  = {181, 136, 99, 255};

    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            Color color = ((row + col) % 2 == 0)
                            ? light
                            : dark;

            DrawRectangle(
                col * TILE_SIZE,
                row * TILE_SIZE,
                TILE_SIZE,
                TILE_SIZE,
                color
            );
        }
    }
}

void Board::DrawPieces() const
{
    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            board[row][col].Draw(
                col * TILE_SIZE + TILE_SIZE / 2,
                row * TILE_SIZE + TILE_SIZE / 2,
                TILE_SIZE
            );
        }
    }
}
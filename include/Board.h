#pragma once

#include <array>
#include <raylib.h>

#include "Piece.h"

class Board
{
public:
    static constexpr int SIZE = 8;
    static constexpr int TILE_SIZE = 80;

    Board();

    void Reset();
    void Draw() const;

    Piece GetPiece(int row, int col) const;
    void SetPiece(int row, int col, const Piece& piece);

    bool IsInside(int row, int col) const;

private:
    std::array<std::array<Piece, SIZE>, SIZE> board;

    void DrawBoard() const;
    void DrawPieces() const;
};

#pragma once

#include <raylib.h>

enum class PieceType
{
    Empty,
    Red,
    Black,
    RedKing,
    BlackKing
};

struct Piece
{
    PieceType type;

    Piece(PieceType pieceType = PieceType::Empty);

    bool IsEmpty() const;
    bool IsRed() const;
    bool IsBlack() const;
    bool IsKing() const;

    void Promote();

    void Draw(int x, int y, int tileSize) const;
};
#include "Piece.h"

Piece::Piece(PieceType pieceType)
{
    type = pieceType;
}

bool Piece::IsEmpty() const
{
    return type == PieceType::Empty;
}

bool Piece::IsRed() const
{
    return type == PieceType::Red ||
           type == PieceType::RedKing;
}

bool Piece::IsBlack() const
{
    return type == PieceType::Black ||
           type == PieceType::BlackKing;
}

bool Piece::IsKing() const
{
    return type == PieceType::RedKing ||
           type == PieceType::BlackKing;
}

void Piece::Promote()
{
    if (type == PieceType::Red)
        type = PieceType::RedKing;

    if (type == PieceType::Black)
        type = PieceType::BlackKing;
}

void Piece::Draw(int x, int y, int tileSize) const
{
    if (IsEmpty())
        return;

    Color pieceColor = IsRed() ? RED : BLACK;

    int radius = tileSize / 2 - 8;

    DrawCircle(x, y, radius, pieceColor);
    DrawCircleLines(x, y, radius, RAYWHITE);

    if (IsKing())
    {
        DrawCircleLines(x, y, radius - 6, GOLD);
        DrawCircleLines(x, y, radius - 3, GOLD);
    }
}
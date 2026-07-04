#pragma once
#include <algorithm>
#include <vector>
#include <raylib.h>
#include "Board.h"
#include <cstdlib>
#include <ctime>

struct Position
{
    int row;
    int col;

    bool operator==(const Position& other) const
    {
        return row == other.row && col == other.col;
    }
};

struct Move
{
    Position from;
    Position to;

    bool isCapture = false;

    Position captured{-1, -1};
};

class Game {
    public:
        Game();

        void Update();
        void Draw();
        Board& GetBoard();
        bool IsRedTurn() const;
        void ExecuteMove(const Move& move);
        std::vector<Move> GetAllMoves(bool redPlayer);

    private:
        Board board;

        bool redTurn = true;
        bool gameOver = false;

        Position selected{-1, -1};

        std::vector<Move> validMoves;

        // Core
        void Reset();
        void SwitchTurn();

        // Input
        void HandleInput();
        void SelectPiece(int row, int col);
        void TryMove(int row, int col);

        // Move validation
        std::vector<Move> GetValidMoves(int row, int col) const;
        bool HasCaptureMove(int row, int col) const;
        bool PlayerHasCapture() const;
        bool HasAnyMove(bool redPlayer);
        bool HasCapture(bool redPlayer);
        bool PlayerMustCapture() const;

        // Helpers
        bool IsCurrentPlayerPiece(const Piece& piece) const;
        bool ShouldPromote(const Piece& piece, int row) const;

        // Drawing
        void DrawSelection() const;
        void DrawValidMoves() const;
        void DrawUI() const;

        // AI
        void AIMove();

        // Winner
        void CheckWinner();
        bool PlayerHasPieces(bool red) const;
        bool PlayerHasMoves(bool red);
};
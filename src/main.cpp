#include <raylib.h>

#include "Game.h"
#include "Board.h"

int main()
{
    InitWindow(
        Board::SIZE * Board::TILE_SIZE,
        Board::SIZE * Board::TILE_SIZE,
        "Checkers"
    );
    std::srand(std::time(nullptr));
    SetTargetFPS(60);

    Game game;

    while (!WindowShouldClose()){
        game.Update();

        BeginDrawing();

        ClearBackground(RAYWHITE);

        game.Draw();

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
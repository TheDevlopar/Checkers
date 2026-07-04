# Checkers (C++ / Raylib)

A simple Checkers game built in C++ using Raylib and CMake.
This project was created as a final year BCA project to learn object-oriented programming, game development concepts, and AI implementation in C++.

## Features
- Player vs AI gameplay
- Standard Checkers movement and capture mechanics
- King promotion
- Forced captures
- Multiple captures in a single turn
- Game over detection with restart functionality
- Built using Raylib and CMake

## How to Run

### Linux

1. Clone the repository
2. Build using CMake
3. Run the executable

Example:

```bash
mkdir build
cd build
cmake ..
make
./Game
```

Or (Without CMake)

```bash
g++ src/*.cpp -Iinclude -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o Checkers
./Checkers
```

---

### Windows (MSYS2 + MinGW)

1. Install Raylib and MinGW through MSYS2.
2. Open the MSYS2 MinGW64 terminal.
3. Build using CMake.

Example:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

Run:

```bash
.\Game.exe
```

## Controls

- Left Mouse Button -> Select and move pieces
- R -> Restart game after game over
- ESC -> Exit

## Design Overview

- `Game` handles the main game loop, player input, AI turns, game rules, and rendering.
- `Board` manages the checkerboard and stores all pieces.
- `Piece` represents an individual checker piece and handles its rendering.

## Future Improvements

- Improve the AI using the Minimax algorithm
- Add sound effects and background music
- Add a start menu and settings screen
- Add move animations
- Highlight the last move made
- Improve the overall UI
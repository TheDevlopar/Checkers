#include "Game.h"

Game::Game()
{
    Reset();
}

void Game::Reset()
{
    board.Reset();

    redTurn = true;
    gameOver = false;

    selected = {-1, -1};

    validMoves.clear();
}

void Game::Update()
{
    if (gameOver)
    {
        if (IsKeyPressed(KEY_R))
            Reset();

        return;
    }

    // Human always plays Red
    if (redTurn)
    {
        HandleInput();
    }
    else
    {
        AIMove();
    }

    CheckWinner();
}

void Game::Draw()
{
    board.Draw();

    DrawSelection();
    DrawValidMoves();
    DrawUI();
}

void Game::SwitchTurn()
{
    redTurn = !redTurn;

    selected = {-1, -1};

    validMoves.clear();
}

void Game::HandleInput()
{
    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        return;

    Vector2 mouse = GetMousePosition();

    int col = mouse.x / Board::TILE_SIZE;
    int row = mouse.y / Board::TILE_SIZE;

    if (!board.IsInside(row, col))
        return;

    if (selected.row == -1)
    {
        SelectPiece(row, col);
    }
    else
    {
        TryMove(row, col);
    }
}

void Game::SelectPiece(int row, int col)
{
    Piece piece = board.GetPiece(row, col);

    if (!IsCurrentPlayerPiece(piece))
        return;

    bool mustCapture = PlayerHasCapture();

    validMoves = GetValidMoves(row, col);

    if (mustCapture)
    {
        validMoves.erase(
            std::remove_if(
                validMoves.begin(),
                validMoves.end(),
                [](const Move& move)
                {
                    return !move.isCapture;
                }),
            validMoves.end()
        );
    }
    if (validMoves.empty())
        return;

    selected = {row, col};
}

void Game::TryMove(int row, int col)
{
    for (const Move& move : validMoves)
    {
        if (move.to.row != row || move.to.col != col){
            continue;
        }
        ExecuteMove(move);
        return;
    }

    selected = {-1, -1};
    validMoves.clear();
}

bool Game::IsCurrentPlayerPiece(const Piece& piece) const
{
    if (piece.IsEmpty())
        return false;

    if (redTurn)
        return piece.IsRed();

    return piece.IsBlack();
}

bool Game::ShouldPromote(const Piece& piece, int row) const
{
    if (piece.IsKing())
        return false;

    if (piece.IsRed() && row == 0)
        return true;

    if (piece.IsBlack() && row == Board::SIZE - 1)
        return true;

    return false;
}

std::vector<Move> Game::GetValidMoves(int row, int col) const
{
    std::vector<Move> moves;

    Piece piece = board.GetPiece(row, col);

    if (piece.IsEmpty()){
        return moves;
    }

    int direction = piece.IsRed() ? -1 : 1;

    auto CheckMove = [&](int dr, int dc)
    {
        int newRow = row + dr;
        int newCol = col + dc;

        if (!board.IsInside(newRow, newCol))
            return;

        // Normal move
        if (board.GetPiece(newRow, newCol).IsEmpty())
        {
            moves.push_back({
                {row, col},
                {newRow, newCol}
            });

            return;
        }

        // Capture
        Piece other = board.GetPiece(newRow, newCol);

        bool enemy =
            (piece.IsRed() && other.IsBlack()) ||
            (piece.IsBlack() && other.IsRed());

        if (!enemy)
            return;

        int jumpRow = row + dr * 2;
        int jumpCol = col + dc * 2;

        if (!board.IsInside(jumpRow, jumpCol))
            return;

        if (!board.GetPiece(jumpRow, jumpCol).IsEmpty())
            return;

        moves.push_back({
            {row, col},
            {jumpRow, jumpCol},
            true,
            {newRow, newCol}
        });
    };

    if (piece.IsKing())
    {
        CheckMove(-1, -1);
        CheckMove(-1, 1);
        CheckMove(1, -1);
        CheckMove(1, 1);
    }
    else
    {
        CheckMove(direction, -1);
        CheckMove(direction, 1);
    }

    return moves;
}

void Game::DrawSelection() const
{
    if (selected.row == -1)
        return;

    DrawRectangleLines(
        selected.col * Board::TILE_SIZE,
        selected.row * Board::TILE_SIZE,
        Board::TILE_SIZE,
        Board::TILE_SIZE,
        YELLOW
    );
}

void Game::DrawValidMoves() const
{
    for (const Move& move : validMoves)
    {
        int x = move.to.col * Board::TILE_SIZE + Board::TILE_SIZE / 2;
        int y = move.to.row * Board::TILE_SIZE + Board::TILE_SIZE / 2;

        DrawCircle(x, y, 8, GREEN);
    }
}

void Game::DrawUI() const
{
    const char* turn = redTurn ? "Your Turn" : "AI Thinking...";

    DrawRectangle(0, 0, 220, 35, Fade(BLACK, 0.5f));

    DrawText(
        turn,
        10,
        8,
        20,
        WHITE
    );

    if (gameOver)
    {
        DrawText(
            "Game Over! Press R",
            180,
            300,
            30,
            YELLOW
        );
    }
}

void Game::AIMove()
{
    auto moves = GetAllMoves(false);

    if (moves.empty())
        return;

    std::vector<Move> captures;

    for (const auto& move : moves)
    {
        if (move.isCapture)
            captures.push_back(move);
    }

    if (!captures.empty())
        moves = captures;

    int index = rand() % moves.size();

    ExecuteMove(moves[index]);
}

void Game::CheckWinner()
{
    if (!PlayerHasPieces(true) || !PlayerHasMoves(true))
    {
        gameOver = true;
        return;
    }

    if (!PlayerHasPieces(false) || !PlayerHasMoves(false))
    {
        gameOver = true;
        return;
    }
}

bool Game::PlayerHasPieces(bool red) const
{
    for (int row = 0; row < Board::SIZE; row++)
    {
        for (int col = 0; col < Board::SIZE; col++)
        {
            Piece piece = board.GetPiece(row, col);

            if (red && piece.IsRed())
                return true;

            if (!red && piece.IsBlack())
                return true;
        }
    }

    return false;
}

bool Game::PlayerHasMoves(bool red)
{
    bool previousTurn = redTurn;
    redTurn = red;

    for (int row = 0; row < Board::SIZE; row++)
    {
        for (int col = 0; col < Board::SIZE; col++)
        {
            Piece piece = board.GetPiece(row, col);

            if (!IsCurrentPlayerPiece(piece))
                continue;

            if (!GetValidMoves(row, col).empty())
            {
                redTurn = previousTurn;
                return true;
            }
        }
    }

    redTurn = previousTurn;
    return false;
}

bool Game::HasCaptureMove(int row, int col) const
{
    auto moves = GetValidMoves(row, col);

    for (const auto& move : moves)
    {
        if (move.isCapture)
            return true;
    }

    return false;
}

bool Game::PlayerHasCapture() const
{
    for (int row = 0; row < Board::SIZE; row++)
    {
        for (int col = 0; col < Board::SIZE; col++)
        {
            Piece piece = board.GetPiece(row, col);

            if (!IsCurrentPlayerPiece(piece))
                continue;

            if (HasCaptureMove(row, col))
                return true;
        }
    }

    return false;
}

Board& Game::GetBoard()
{
    return board;
}

bool Game::IsRedTurn() const
{
    return redTurn;
}

std::vector<Move> Game::GetAllMoves(bool redPlayer)
{
    bool previous = redTurn;
    redTurn = redPlayer;

    std::vector<Move> moves;

    for (int row = 0; row < Board::SIZE; row++)
    {
        for (int col = 0; col < Board::SIZE; col++)
        {
            Piece piece = board.GetPiece(row, col);

            if (!IsCurrentPlayerPiece(piece))
                continue;

            auto pieceMoves = GetValidMoves(row, col);

            moves.insert(
                moves.end(),
                pieceMoves.begin(),
                pieceMoves.end()
            );
        }
    }

    redTurn = previous;

    return moves;
}

void Game::ExecuteMove(const Move& move){
    selected = {-1, -1};
    validMoves.clear();
    Piece piece = board.GetPiece(move.from.row, move.from.col);

    board.SetPiece(move.to.row, move.to.col, piece);
    board.SetPiece(move.from.row, move.from.col, Piece());

    if (move.isCapture)
    {
        board.SetPiece(
            move.captured.row,
            move.captured.col,
            Piece()
        );
    }

    piece = board.GetPiece(move.to.row, move.to.col);

    if (ShouldPromote(piece, move.to.row))
    {
        piece.Promote();
        board.SetPiece(move.to.row, move.to.col, piece);
    }

    if (move.isCapture && HasCaptureMove(move.to.row, move.to.col))
    {
        selected = move.to;
        validMoves = GetValidMoves(move.to.row, move.to.col);
    }
    else
    {
        SwitchTurn();
    }
}
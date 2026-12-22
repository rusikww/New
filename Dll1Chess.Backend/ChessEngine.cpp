#include <cstdlib>

#ifdef _WIN32
#define CHESS_API extern "C" __declspec(dllexport)
#else
#define CHESS_API extern "C"
#endif

// Positive numbers are white pieces, negative numbers are black pieces.
enum Piece { Empty, Pawn, Knight, Bishop, Rook, Queen, King };

struct Position
{
    int board[8][8];
};

static Position game = {};

static bool Inside(int row, int column)
{
    return row >= 0 && row < 8 && column >= 0 && column < 8;
}

CHESS_API void ResetGame()
{
    game = {};
    const int backRow[8] = { Rook, Knight, Bishop, Queen, King, Bishop, Knight, Rook };
    for (int column = 0; column < 8; column++)
    {
        game.board[0][column] = -backRow[column];
        game.board[1][column] = -Pawn;
        game.board[6][column] = Pawn;
        game.board[7][column] = backRow[column];
    }
}

CHESS_API int GetPiece(int row, int column)
{
    if (!Inside(row, column))
        return Empty;
    return game.board[row][column];
}

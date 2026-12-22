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
    int turn;
};

static Position game = {};

static bool Inside(int row, int column)
{
    return row >= 0 && row < 8 && column >= 0 && column < 8;
}

CHESS_API void ResetGame()
{
    game = {};
    game.turn = 1;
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

static int Sign(int value)
{
    return (value > 0) - (value < 0);
}

static bool ClearPath(const Position& position, int r1, int c1, int r2, int c2)
{
    int dr = Sign(r2 - r1);
    int dc = Sign(c2 - c1);
    int row = r1 + dr;
    int column = c1 + dc;
    while (row != r2 || column != c2)
    {
        if (position.board[row][column] != Empty)
            return false;
        row += dr;
        column += dc;
    }
    return true;
}

static bool CanMove(const Position& position, int r1, int c1, int r2, int c2)
{
    if (!Inside(r1, c1) || !Inside(r2, c2) || (r1 == r2 && c1 == c2))
        return false;

    int piece = position.board[r1][c1];
    int target = position.board[r2][c2];
    if (piece == Empty || (target != Empty && Sign(piece) == Sign(target)))
        return false;

    int dr = r2 - r1;
    int dc = c2 - c1;
    int ar = std::abs(dr);
    int ac = std::abs(dc);

    switch (std::abs(piece))
    {
    case Pawn:
    {
        int direction = piece > 0 ? -1 : 1;
        int startRow = piece > 0 ? 6 : 1;
        if (dc == 0 && target == Empty)
        {
            if (dr == direction)
                return true;
            return r1 == startRow && dr == 2 * direction &&
                position.board[r1 + direction][c1] == Empty;
        }
        return ac == 1 && dr == direction && target != Empty;
    }
    case Knight:
        return (ar == 2 && ac == 1) || (ar == 1 && ac == 2);
    case Bishop:
        return ar == ac && ClearPath(position, r1, c1, r2, c2);
    case Rook:
        return (dr == 0 || dc == 0) && ClearPath(position, r1, c1, r2, c2);
    case Queen:
        return (ar == ac || dr == 0 || dc == 0) && ClearPath(position, r1, c1, r2, c2);
    case King:
        return ar <= 1 && ac <= 1;
    }
    return false;
}

// Attack checks differ from pawn movement: only the diagonals are attacked.
static bool IsSquareAttacked(const Position& position, int row, int column, int byColor)
{
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            int piece = position.board[r][c];
            if (Sign(piece) != byColor)
                continue;
            if (std::abs(piece) == Pawn)
            {
                if (row - r == -byColor && std::abs(column - c) == 1)
                    return true;
            }
            else if (std::abs(piece) == King)
            {
                if ((r != row || c != column) &&
                    std::abs(row - r) <= 1 && std::abs(column - c) <= 1)
                    return true;
            }
            else if (CanMove(position, r, c, row, column))
                return true;
        }
    }
    return false;
}

static bool InCheck(const Position& position, int color)
{
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (position.board[r][c] == color * King)
                return IsSquareAttacked(position, r, c, -color);
    return true;
}

static void ApplyMove(Position& position, int r1, int c1, int r2, int c2)
{
    position.board[r2][c2] = position.board[r1][c1];
    position.board[r1][c1] = Empty;
}

static bool LegalMove(const Position& position, int r1, int c1, int r2, int c2)
{
    if (!CanMove(position, r1, c1, r2, c2))
        return false;
    if (Sign(position.board[r1][c1]) != position.turn ||
        std::abs(position.board[r2][c2]) == King)
        return false;

    Position next = position;
    ApplyMove(next, r1, c1, r2, c2);
    return !InCheck(next, position.turn);
}

static bool HasLegalMoves(const Position& position)
{
    for (int r1 = 0; r1 < 8; r1++)
        for (int c1 = 0; c1 < 8; c1++)
            if (Sign(position.board[r1][c1]) == position.turn)
                for (int r2 = 0; r2 < 8; r2++)
                    for (int c2 = 0; c2 < 8; c2++)
                        if (LegalMove(position, r1, c1, r2, c2))
                            return true;
    return false;
}

// 0 = normal game, 1 = check, 2 = checkmate.
CHESS_API int GetGameStatus()
{
    if (!InCheck(game, game.turn))
        return 0;
    return HasLegalMoves(game) ? 1 : 2;
}

CHESS_API int CanMovePiece(int r1, int c1, int r2, int c2)
{
    return LegalMove(game, r1, c1, r2, c2) ? 1 : 0;
}

CHESS_API int MovePiece(int r1, int c1, int r2, int c2)
{
    if (!CanMovePiece(r1, c1, r2, c2))
        return 0;
    ApplyMove(game, r1, c1, r2, c2);
    game.turn = -game.turn;
    return 1;
}

CHESS_API int GetTurn()
{
    return game.turn;
}

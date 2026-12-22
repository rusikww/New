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
    bool castle[2][2]; // [color][0 = long, 1 = short]
    int enPassantRow;
    int enPassantColumn;
    int openingMoves;
    bool drawOffered;
    bool agreedDraw;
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
    game.enPassantRow = -1;
    game.enPassantColumn = -1;
    for (int color = 0; color < 2; color++)
        for (int side = 0; side < 2; side++)
            game.castle[color][side] = true;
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

static int ColorIndex(int color)
{
    return color == 1 ? 0 : 1;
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
        if (ac != 1 || dr != direction)
            return false;
        if (target != Empty)
            return true;
        return r2 == position.enPassantRow && c2 == position.enPassantColumn &&
            position.board[r1][c2] == -Sign(piece) * Pawn;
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
    {
        if (ar <= 1 && ac <= 1)
            return true;
        int home = piece > 0 ? 7 : 0;
        if (r1 != home || r2 != home || c1 != 4 || ac != 2)
            return false;
        int side = dc > 0 ? 1 : 0;
        int rookColumn = side == 1 ? 7 : 0;
        return position.castle[ColorIndex(Sign(piece))][side] &&
            position.board[home][rookColumn] == Sign(piece) * Rook &&
            ClearPath(position, home, c1, home, rookColumn);
    }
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

static void DisableRookCastle(Position& position, int row, int column, int color)
{
    int home = color == 1 ? 7 : 0;
    if (row == home && (column == 0 || column == 7))
        position.castle[ColorIndex(color)][column == 7 ? 1 : 0] = false;
}

static void ApplyMove(Position& position, int r1, int c1, int r2, int c2,
    int promotion = Queen)
{
    int piece = position.board[r1][c1];
    int target = position.board[r2][c2];
    int color = Sign(piece);
    if (std::abs(target) == Rook)
        DisableRookCastle(position, r2, c2, Sign(target));
    if (std::abs(piece) == Rook)
        DisableRookCastle(position, r1, c1, color);

    if (std::abs(piece) == King)
    {
        position.castle[ColorIndex(color)][0] = false;
        position.castle[ColorIndex(color)][1] = false;
        if (std::abs(c2 - c1) == 2)
        {
            int rookColumn = c2 > c1 ? 7 : 0;
            int rookDestination = c2 > c1 ? 5 : 3;
            position.board[r1][rookDestination] = color * Rook;
            position.board[r1][rookColumn] = Empty;
        }
    }

    if (std::abs(piece) == Pawn && c1 != c2 && target == Empty)
        position.board[r1][c2] = Empty; // En passant.

    position.enPassantRow = -1;
    position.enPassantColumn = -1;
    if (std::abs(piece) == Pawn && std::abs(r2 - r1) == 2)
    {
        position.enPassantRow = (r1 + r2) / 2;
        position.enPassantColumn = c1;
    }

    position.board[r1][c1] = Empty;
    position.board[r2][c2] = piece;
    if (std::abs(piece) == Pawn && (r2 == 0 || r2 == 7))
        position.board[r2][c2] = color * promotion;
}

static bool LegalMove(const Position& position, int r1, int c1, int r2, int c2)
{
    if (!CanMove(position, r1, c1, r2, c2))
        return false;
    if (Sign(position.board[r1][c1]) != position.turn ||
        std::abs(position.board[r2][c2]) == King)
        return false;

    if (std::abs(position.board[r1][c1]) == King && std::abs(c2 - c1) == 2)
    {
        if (InCheck(position, position.turn))
            return false;
        Position middle = position;
        int middleColumn = (c1 + c2) / 2;
        middle.board[r1][c1] = Empty;
        middle.board[r1][middleColumn] = position.turn * King;
        if (InCheck(middle, position.turn))
            return false;
    }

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

// Dead positions covered here: kings only, king with a single minor piece,
// or only bishops, all on squares of the same color.
static bool InsufficientMaterial(const Position& position)
{
    int minorCount = 0;
    int knights = 0;
    int bishopColor = -1;
    bool bishopsSameColor = true;

    for (int row = 0; row < 8; row++)
    {
        for (int column = 0; column < 8; column++)
        {
            int piece = std::abs(position.board[row][column]);
            if (piece == Pawn || piece == Rook || piece == Queen)
                return false;
            if (piece == Knight)
            {
                knights++;
                minorCount++;
            }
            if (piece == Bishop)
            {
                minorCount++;
                int color = (row + column) % 2;
                if (bishopColor == -1)
                    bishopColor = color;
                else if (bishopColor != color)
                    bishopsSameColor = false;
            }
        }
    }
    return minorCount <= 1 || (knights == 0 && bishopsSameColor);
}

// 0 = normal, 1 = check, 2 = checkmate, 3 = stalemate,
// 4 = insufficient material, 5 = draw by agreement.
CHESS_API int GetGameStatus()
{
    if (game.agreedDraw)
        return 5;
    bool check = InCheck(game, game.turn);
    if (!HasLegalMoves(game))
        return check ? 2 : 3;
    if (InsufficientMaterial(game))
        return 4;
    return check ? 1 : 0;
}

// Draw by agreement requires at least one completed move from each player.
CHESS_API int CanOfferDraw()
{
    return game.openingMoves >= 2 && GetGameStatus() < 2 && !game.drawOffered;
}

CHESS_API int OfferDraw()
{
    if (!CanOfferDraw())
        return 0;
    game.drawOffered = true;
    return 1;
}

CHESS_API int RespondToDraw(int accepted)
{
    if (!game.drawOffered || game.openingMoves < 2 || GetGameStatus() >= 2)
        return 0;
    game.drawOffered = false;
    if (accepted != 0)
        game.agreedDraw = true;
    return 1;
}

CHESS_API int CanMovePiece(int r1, int c1, int r2, int c2)
{
    return GetGameStatus() < 2 && LegalMove(game, r1, c1, r2, c2) ? 1 : 0;
}

CHESS_API int NeedsPromotion(int r1, int c1, int r2, int c2)
{
    return CanMovePiece(r1, c1, r2, c2) &&
        std::abs(game.board[r1][c1]) == Pawn && (r2 == 0 || r2 == 7);
}

CHESS_API int MovePieceWithPromotion(int r1, int c1, int r2, int c2, int promotion)
{
    if (!CanMovePiece(r1, c1, r2, c2))
        return 0;
    if (NeedsPromotion(r1, c1, r2, c2) &&
        promotion != Queen && promotion != Rook && promotion != Bishop && promotion != Knight)
        return 0;
    ApplyMove(game, r1, c1, r2, c2, promotion);
    if (game.openingMoves < 2)
        game.openingMoves++;
    game.drawOffered = false;
    game.turn = -game.turn;
    return 1;
}

CHESS_API int MovePiece(int r1, int c1, int r2, int c2)
{
    return MovePieceWithPromotion(r1, c1, r2, c2, Queen);
}

CHESS_API int GetTurn()
{
    return game.turn;
}

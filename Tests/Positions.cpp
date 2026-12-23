// Standalone fixture: compile the unchanged engine in this test executable only.
#include "../Dll1Chess.Backend/ChessEngine.cpp"
#include <iostream>

int failures = 0;

void Check(const char* name, int expected, int actual)
{
    std::cout << name << " | " << expected << " | " << actual;
    if (expected == actual)
        std::cout << " | PASS\n";
    else
    {
        std::cout << " | FAIL\n";
        failures++;
    }
}

void Kings()
{
    game = {};
    game.enPassantRow = game.enPassantColumn = -1;
    game.turn = 1;
    game.board[7][4] = King;
    game.board[0][0] = -King;
}

int main()
{
    Kings();
    Check("Kings only", 4, GetGameStatus());
    Check("Move after dead position", 0, MovePiece(7,4,6,4));
    game.board[7][1] = Knight;
    Check("King and knight", 4, GetGameStatus());
    game.board[7][1] = Bishop;
    Check("King and bishop", 4, GetGameStatus());
    game.board[0][2] = -Bishop;
    Check("Same color bishops", 4, GetGameStatus());
    game.board[0][2] = Empty;
    game.board[0][5] = -Bishop;
    Check("Opposite color bishops", 0, GetGameStatus());

    Kings();
    game.board[7][4] = Empty;
    game.board[2][2] = King;
    game.board[2][1] = Queen;
    game.turn = -1;
    Check("Stalemate a8 c6 b6", 3, GetGameStatus());

    // Deliberately artificial turn to exercise the king capture guard.
    Kings();
    game.board[1][0] = Rook;
    Check("Capture king a7-a8", 0, MovePiece(1,0,0,0));
    Check("Black king still on a8", -King, GetPiece(0,0));

    Kings();
    game.board[0][4] = -Rook;
    game.board[6][4] = Rook;
    Check("Pinned rook e2-f2", 0, MovePiece(6,4,6,5));
    for (int file = 4; file <= 6; file++)
    {
        Kings();
        game.board[7][7] = Rook;
        game.castle[0][1] = true;
        game.board[0][file] = -Rook;
        const char* names[] = {"Castle in check", "Castle through check", "Castle into check"};
        Check(names[file - 4], 0, MovePiece(7,4,7,6));
    }
    return failures == 0 ? 0 : 1;
}

#include "../Dll1Chess.Backend/ChessEngine.cpp"
#include <iostream>
#include <sstream>
#include <string>

int passed = 0;
int failed = 0;

void Check(const char* name, bool result)
{
    std::cout << name << " | " << (result ? "PASS" : "FAIL") << '\n';
    if (result) passed++;
    else failed++;
}

int Row(char rank) { return '8' - rank; }
int Col(char file) { return file - 'a'; }
int Move(const std::string& m)
{
    return MovePiece(Row(m[1]), Col(m[0]), Row(m[3]), Col(m[2]));
}
int PieceAt(const std::string& s) { return GetPiece(Row(s[1]), Col(s[0])); }

void Start(const std::string& moves = "")
{
    ResetGame();
    std::istringstream input(moves);
    std::string m;
    while (input >> m)
        if (Move(m) != 1)
        {
            std::cerr << "Invalid setup: " << moves << '\n';
            std::exit(2);
        }
}

std::string Board()
{
    std::string result;
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            result += char('0' + GetPiece(r, c) + 6);
    return result;
}

void TryMove(const char* name, const std::string& setup, const std::string& m, bool allowed)
{
    Start(setup);
    std::string before = Board();
    int turn = GetTurn(), status = GetGameStatus();
    int piece = PieceAt(m.substr(0, 2));
    int can = CanMovePiece(Row(m[1]), Col(m[0]), Row(m[3]), Col(m[2]));
    bool preview = Board() == before && GetTurn() == turn && GetGameStatus() == status;
    int moved = Move(m);
    bool correct;
    if (allowed)
        correct = can == 1 && moved == 1 && PieceAt(m.substr(0, 2)) == 0 &&
            PieceAt(m.substr(2)) == piece && GetTurn() == -turn;
    else
        correct = can == 0 && moved == 0 && Board() == before &&
            GetTurn() == turn && GetGameStatus() == status;
    Check(name, preview && correct);
}

void Castle(const char* name, const std::string& setup, const char* m,
            const char* king, const char* rook, const char* corner)
{
    Start(setup);
    Check(name, Move(m) == 1 && PieceAt(king) == 6 && PieceAt(rook) == 4 &&
        PieceAt("e1") == 0 && PieceAt(corner) == 0 && GetTurn() == -1);
}

int main()
{
    const std::string open = "e2e4 e7e5";
    const std::string rook = "a2a4 h7h6 b2b3 h6h5";
    TryMove("Pawn", "", "e2e4", true);
    TryMove("Pawn three squares", "", "e2e5", false);
    TryMove("Rook", rook, "a1a3", true);
    TryMove("Rook diagonal", rook, "a1b2", false);
    TryMove("Knight jump", "", "g1f3", true);
    TryMove("Knight straight", "", "g1g3", false);
    TryMove("Bishop", open, "f1c4", true);
    TryMove("Bishop straight", open, "f1f3", false);
    TryMove("Queen", open, "d1h5", true);
    TryMove("Queen as knight", open, "d1e3", false);
    TryMove("King", open, "e1e2", true);
    TryMove("King two squares", open, "e1e3", false);
    TryMove("Blocked rook", "", "a1a5", false);
    TryMove("Blocked bishop", "", "c1h6", false);
    TryMove("Blocked queen", "", "d1d5", false);
    TryMove("Capture", "e2e4 d7d5", "e4d5", true);
    TryMove("Empty diagonal", "e2e4 d7d5", "e4f5", false);
    TryMove("Own piece", "", "b1d2", false);
    TryMove("White moves twice", "e2e4", "d2d4", false);
    TryMove("Black reply", "e2e4", "e7e5", true);
    TryMove("Empty source", "", "a3a4", false);
    TryMove("Same square", "", "a2a2", false);
    TryMove("Right edge", "", "h2i3", false);
    TryMove("Left edge", "", "a2`3", false);
    TryMove("Source outside", "", "a9a8", false);
    TryMove("Bottom edge", "", "a2a0", false);

    const std::string check = "e2e4 d7d5 f1b5";
    Start(check);
    Check("Check", GetGameStatus() == 1);
    TryMove("Ignore check", check, "a7a6", false);
    TryMove("Escape check", check, "c7c6", true);
    Check("Check cleared", GetGameStatus() == 0);
    const std::string mate = "f2f3 e7e5 g2g4 d8h4";
    Start(mate);
    Check("Checkmate", GetGameStatus() == 2 && GetTurn() == 1);
    TryMove("Move after mate", mate, "a2a3", false);
    Check("Draw after mate", OfferDraw() == 0);
    Castle("Short castle", "e2e4 e7e5 g1f3 b8c6 f1c4 g8f6", "e1g1", "g1", "f1", "h1");
    Castle("Long castle", "d2d4 d7d5 b1c3 g8f6 c1f4 b8c6 d1d2 e7e6", "e1c1", "c1", "d1", "a1");
    TryMove("Blocked castle", "", "e1g1", false);
    TryMove("Rook has moved", "e2e4 e7e5 g1f3 b8c6 f1c4 g8f6 h1g1 a7a6 g1h1 a6a5", "e1g1", false);
    const std::string promotion = "a2a4 h7h5 a4a5 h5h4 a5a6 h4h3 a6b7 h3g2";
    const char* names[] = {"Promotion knight", "Promotion bishop", "Promotion rook", "Promotion queen"};
    for (int type = 2; type <= 5; type++)
    {
        Start(promotion);
        Check(names[type - 2], NeedsPromotion(1,1,0,0) == 1 &&
            MovePieceWithPromotion(1,1,0,0,type) == 1 && PieceAt("a8") == type &&
            PieceAt("b7") == 0 && GetTurn() == -1);
    }
    Start(promotion);
    std::string before = Board();
    Check("Promotion to king rejected", MovePieceWithPromotion(1,1,0,0,6) == 0 &&
        Board() == before && GetTurn() == 1);
    const std::string ep = "e2e4 a7a6 e4e5 d7d5";
    Start(ep);
    Check("En passant", Move("e5d6") == 1 && PieceAt("d6") == 1 && PieceAt("d5") == 0 && PieceAt("e5") == 0);
    TryMove("Expired en passant", ep + " h2h3 a6a5", "e5d6", false);

    Start();
    std::string initial = Board();
    Check("Draw before first move", OfferDraw() == 0 && RespondToDraw(1) == 0 && GetGameStatus() == 0);
    Start("e2e4");
    Check("Draw after one move", OfferDraw() == 0 && RespondToDraw(1) == 0 && GetGameStatus() == 0);
    Start("d2d4 d7d5");
    Check("Response without offer", RespondToDraw(1) == 0);
    Check("Offer and decline", OfferDraw() == 1 && OfferDraw() == 0 && RespondToDraw(0) == 1 && GetGameStatus() == 0 && Move("e2e4") == 1);
    Check("Agreed draw", OfferDraw() == 1 && RespondToDraw(1) == 1 && GetGameStatus() == 5);
    before = Board();
    Check("Move after draw", Move("e7e5") == 0 && Board() == before && GetTurn() == -1 && GetGameStatus() == 5);
    ResetGame();
    Check("Reset after draw", Board() == initial && GetTurn() == 1 && GetGameStatus() == 0 && Move("e2e4") == 1);
    Start(mate);
    ResetGame();
    Check("Reset after mate", Board() == initial && GetTurn() == 1 && GetGameStatus() == 0 && Move("d2d4") == 1);

    // Additional checks for the new function in PR #34.
    Start();
    Check("Draw button before moves", CanOfferDraw() == 0);
    Check("Invalid move does not unlock draw", Move("e2e5") == 0 && CanOfferDraw() == 0);
    Check("Draw button after white move", Move("e2e4") == 1 && CanOfferDraw() == 0);
    Check("Draw button after black move", Move("e7e5") == 1 && CanOfferDraw() == 1);
    Check("Pending offer disables button", OfferDraw() == 1 && CanOfferDraw() == 0);
    Check("Decline re-enables button", RespondToDraw(0) == 1 && CanOfferDraw() == 1);
    Check("Accepted draw disables button", OfferDraw() == 1 && RespondToDraw(1) == 1 && CanOfferDraw() == 0);
    ResetGame();
    Check("New game disables draw again", CanOfferDraw() == 0 && GetGameStatus() == 0);
    Start(mate);
    Check("Mate disables draw button", CanOfferDraw() == 0);

    std::cout << "PASS=" << passed << " FAIL=" << failed << '\n';
    return failed == 0 ? 0 : 1;
}

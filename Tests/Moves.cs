using static Chess.Frontend.NativeChess;
using System.Runtime.InteropServices;
using System.Text;

partial class Tests
{
    [DllImport("Chess.Backend.dll", CallingConvention = CallingConvention.Cdecl)]
    static extern int TestBackend();

    static int failures;
    static int Row(char rank) => '8' - rank;
    static int Col(char file) => file - 'a';
    static int Piece(string square) => GetPiece(Row(square[1]), Col(square[0]));

    static string Board()
    {
        string result = "";
        for (int r = 0; r < 8; r++)
            for (int c = 0; c < 8; c++)
                result += GetPiece(r, c) + ",";
        return result;
    }

    static void Check(string name, string expected, string actual)
    {
        string status = "PASS";
        if (expected != actual)
        {
            status = "FAIL";
            failures++;
        }
        Console.WriteLine($"{name} | {expected} | {actual} | {status}");
    }

    static int Move(string m)
    {
        return MovePiece(Row(m[1]), Col(m[0]), Row(m[3]), Col(m[2]));
    }

    static void Start(string moves)
    {
        ResetGame();
        foreach (string m in moves.Split(' ', StringSplitOptions.RemoveEmptyEntries))
            if (Move(m) != 1)
                throw new Exception("Ошибка подготовки позиции: " + moves + " на ходе " + m);
    }

    // Сравниваем разрешение, результат, всю доску, очередь и статус.
    static void TryMove(string name, string moves, string m, bool allowed)
    {
        Start(moves);
        int turn = GetTurn();
        int status = GetGameStatus();
        string before = Board();
        int piece = Piece(m.Substring(0, 2));
        int can = CanMovePiece(Row(m[1]), Col(m[0]), Row(m[3]), Col(m[2]));
        bool preview = before == Board() && turn == GetTurn() && status == GetGameStatus();
        int moved = Move(m);
        bool unchanged = before == Board() && turn == GetTurn() && status == GetGameStatus();
        bool correct = Piece(m.Substring(0, 2)) == 0 && Piece(m.Substring(2)) == piece && GetTurn() == -turn;
        string expected = allowed ? "1/1, фигура и очередь верны" : "0/0, без изменений";
        string actual = can + "/" + moved;
        if (!preview) actual += ", проверка изменила позицию";
        if (unchanged) actual += ", без изменений";
        else if (correct) actual += ", фигура и очередь верны";
        else actual += ", неверное состояние";
        Check(name + " " + m, expected, actual);
    }

    static void Main()
    {
        Console.OutputEncoding = Encoding.UTF8;
        Check("P/Invoke TestBackend", "42", TestBackend().ToString());
        string open = "e2e4 e7e5";
        string rook = "a2a4 h7h6 b2b3 h6h5";
        TryMove("Пешка", "", "e2e4", true);
        TryMove("Пешка на три поля", "", "e2e5", false);
        TryMove("Ладья", rook, "a1a3", true);
        TryMove("Ладья по диагонали", rook, "a1b2", false);
        TryMove("Конь через фигуры", "", "g1f3", true);
        TryMove("Конь прямо", "", "g1g3", false);
        TryMove("Слон", open, "f1c4", true);
        TryMove("Слон прямо", open, "f1f3", false);
        TryMove("Ферзь", open, "d1h5", true);
        TryMove("Ферзь как конь", open, "d1e3", false);
        TryMove("Король", open, "e1e2", true);
        TryMove("Король на два поля", open, "e1e3", false);
        TryMove("Преграда ладье", "", "a1a5", false);
        TryMove("Преграда слону", "", "c1h6", false);
        TryMove("Преграда ферзю", "", "d1d5", false);
        TryMove("Взятие противника", "e2e4 d7d5", "e4d5", true);
        TryMove("Пустая диагональ", "e2e4 d7d5", "e4f5", false);
        TryMove("Своя пешка", "", "b1d2", false);
        TryMove("Повторный ход белых", "e2e4", "d2d4", false);
        TryMove("Ответ чёрных", "e2e4", "e7e5", true);
        TryMove("Пустой источник", "", "a3a4", false);
        TryMove("Нулевая длина", "", "a2a2", false);
        TryMove("За правый край", "", "h2i3", false);
        TryMove("За левый край", "", "a2\u00603", false);
        TryMove("Источник за доской", "", "a9a8", false);
        TryMove("За нижний край", "", "a2a0", false);
        Rules();
        Environment.ExitCode = failures == 0 ? 0 : 1;
    }
}

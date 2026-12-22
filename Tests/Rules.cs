using static Chess.Frontend.NativeChess;

partial class Tests
{
    static void Castle(string moves, string move, string king, string rook, string corner)
    {
        Start(moves);
        int result = Move(move);
        Check("Рокировка " + move, "1, 6, 4, 0, 0, -1",
            $"{result}, {Piece(king)}, {Piece(rook)}, {Piece("e1")}, {Piece(corner)}, {GetTurn()}");
    }

    static void Rules()
    {
        string check = "e2e4 d7d5 f1b5";
        Start(check);
        Check("Шах чёрным", "1", GetGameStatus().ToString());
        TryMove("Игнорирование шаха", check, "a7a6", false);
        TryMove("Защита от шаха", check, "c7c6", true);
        Check("Шах снят", "0", GetGameStatus().ToString());

        string mate = "f2f3 e7e5 g2g4 d8h4";
        Start(mate);
        Check("Мат белым: статус и очередь", "2, 1", $"{GetGameStatus()}, {GetTurn()}");
        TryMove("После мата", mate, "a2a3", false);
        Check("Предложение после мата", "0", OfferDraw().ToString());

        Castle("e2e4 e7e5 g1f3 b8c6 f1c4 g8f6", "e1g1", "g1", "f1", "h1");
        Castle("d2d4 d7d5 b1c3 g8f6 c1f4 b8c6 d1d2 e7e6", "e1c1", "c1", "d1", "a1");
        TryMove("Рокировка сквозь фигуры", "", "e1g1", false);
        TryMove("Ладья уже ходила", "e2e4 e7e5 g1f3 b8c6 f1c4 g8f6 h1g1 a7a6 g1h1 a6a5", "e1g1", false);

        string promotion = "a2a4 h7h5 a4a5 h5h4 a5a6 h4h3 a6b7 h3g2";
        string[] names = { "", "", "конь", "слон", "ладья", "ферзь" };
        for (int type = 2; type <= 5; type++)
        {
            Start(promotion);
            int need = NeedsPromotion(1, 1, 0, 0);
            int result = MovePieceWithPromotion(1, 1, 0, 0, type);
            Check("Превращение: " + names[type], $"1, 1, {type}, 0, -1",
                $"{need}, {result}, {Piece("a8")}, {Piece("b7")}, {GetTurn()}");
        }
        Start(promotion);
        string before = Board();
        Check("Превращение в короля", "0, True, 1",
            $"{MovePieceWithPromotion(1, 1, 0, 0, 6)}, {Board() == before}, {GetTurn()}");

        string ep = "e2e4 a7a6 e4e5 d7d5";
        Start(ep);
        Check("На проходе: ход, d6, d5, e5", "1, 1, 0, 0",
            $"{Move("e5d6")}, {Piece("d6")}, {Piece("d5")}, {Piece("e5")}");
        TryMove("Просроченное взятие на проходе", ep + " h2h3 a6a5", "e5d6", false);

        ResetGame();
        string initial = Board();
        // ФИДЕ 5.2.3: для ничьей по соглашению оба должны сделать ход.
        foreach (string moves in new[] { "", "e2e4" })
        {
            Start(moves);
            OfferDraw();
            RespondToDraw(1);
            string label = moves == "" ? "до первого хода" : "после одного полухода";
            Check("Ничья " + label + ": статус", "0", GetGameStatus().ToString());
        }

        Start("d2d4 d7d5");
        Check("Ответ без предложения", "0", RespondToDraw(1).ToString());
        Check("Предложение и отказ", "1, 0, 1, 0, 1",
            $"{OfferDraw()}, {OfferDraw()}, {RespondToDraw(0)}, {GetGameStatus()}, {Move("e2e4")}");
        Check("Ничья по соглашению", "1, 1, 5", $"{OfferDraw()}, {RespondToDraw(1)}, {GetGameStatus()}");
        before = Board();
        Check("После ничьей", "0, True, -1, 5", $"{Move("e7e5")}, {Board() == before}, {GetTurn()}, {GetGameStatus()}");
        ResetGame();
        Check("Сброс после ничьей", "True, 1, 0, 1", $"{initial == Board()}, {GetTurn()}, {GetGameStatus()}, {Move("e2e4")}");
        Start(mate);
        ResetGame();
        Check("Сброс после мата", "True, 1, 0, 1", $"{initial == Board()}, {GetTurn()}, {GetGameStatus()}, {Move("d2d4")}");
    }
}

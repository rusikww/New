using System.Runtime.InteropServices;

namespace Chess.Frontend
{
    internal static class NativeChess
    {
        private const string Library = "Chess.Backend.dll";

        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
        internal static extern void ResetGame();

        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
        internal static extern int GetPiece(int row, int column);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
        internal static extern int CanMovePiece(int r1, int c1, int r2, int c2);

        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
        internal static extern int MovePiece(int r1, int c1, int r2, int c2);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
        internal static extern int GetTurn();
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
        internal static extern int GetGameStatus();
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
        internal static extern int NeedsPromotion(int r1, int c1, int r2, int c2);

        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
        internal static extern int MovePieceWithPromotion(int r1, int c1, int r2, int c2, int promotion);
        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
        internal static extern int CanOfferDraw();

        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
        internal static extern int OfferDraw();

        [DllImport(Library, CallingConvention = CallingConvention.Cdecl)]
        internal static extern int RespondToDraw(int accepted);
    }
}

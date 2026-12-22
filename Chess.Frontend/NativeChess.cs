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
    }
}

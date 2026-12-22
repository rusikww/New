using System.Runtime.InteropServices;
using System.Windows;

namespace Chess.Frontend
{
    public partial class MainWindow : Window
    {
        [DllImport("Chess.Backend.dll", CallingConvention = CallingConvention.Cdecl)]
        private static extern int TestBackend();

        public MainWindow()
        {
            InitializeComponent();
            Title = "Проверка C++: " + TestBackend();
        }
    }
}

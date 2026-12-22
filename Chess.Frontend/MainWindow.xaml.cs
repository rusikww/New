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
            if (TestBackend() != 42)
                throw new InvalidOperationException("Ошибка подключения C++");
        }

        private void StartGame_Click(object sender, RoutedEventArgs e)
        {
            GameWindow game = new GameWindow();
            Hide();
            try
            {
                game.ShowDialog();
            }
            finally
            {
                Show();
            }
        }

        private void Exit_Click(object sender, RoutedEventArgs e)
        {
            Close();
        }
    }
}

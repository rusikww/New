using System.Windows;
using System.Windows.Controls;
using System.Windows.Media;

namespace Chess.Frontend
{
    public partial class GameWindow : Window
    {
        private readonly Button[,] cells = new Button[8, 8];
        private int selectedRow = -1;
        private int selectedColumn = -1;

        public GameWindow()
        {
            InitializeComponent();
            NativeChess.ResetGame();
            CreateBoard();
        }

        private void CreateBoard()
        {
            BoardGrid.RowDefinitions.Clear();
            BoardGrid.ColumnDefinitions.Clear();
            BoardGrid.Children.Clear();

            for (int i = 0; i < 8; i++)
                BoardGrid.RowDefinitions.Add(new RowDefinition());
            BoardGrid.RowDefinitions.Add(new RowDefinition { Height = new GridLength(24) });
            BoardGrid.ColumnDefinitions.Add(new ColumnDefinition { Width = new GridLength(24) });
            for (int i = 0; i < 8; i++)
                BoardGrid.ColumnDefinitions.Add(new ColumnDefinition());

            for (int i = 0; i < 8; i++)
            {
                AddLabel((8 - i).ToString(), i, 0);
                AddLabel(((char)('A' + i)).ToString(), 8, i + 1);
            }

            for (int row = 0; row < 8; row++)
            {
                for (int column = 0; column < 8; column++)
                {
                    Button cell = new Button();
                    cell.BorderThickness = new Thickness(0);
                    cell.FontSize = 36;
                    cell.FontFamily = new FontFamily("Segoe UI Symbol");
                    cell.Padding = new Thickness(0);
                    // A plain template keeps the square color even on mouse hover.
                    ControlTemplate template = new ControlTemplate(typeof(Button));
                    FrameworkElementFactory border = new FrameworkElementFactory(typeof(Border));
                    border.SetValue(Border.BackgroundProperty, new TemplateBindingExtension(Button.BackgroundProperty));
                    FrameworkElementFactory presenter = new FrameworkElementFactory(typeof(ContentPresenter));
                    presenter.SetValue(HorizontalAlignmentProperty, HorizontalAlignment.Center);
                    presenter.SetValue(VerticalAlignmentProperty, VerticalAlignment.Center);
                    border.AppendChild(presenter);
                    template.VisualTree = border;
                    cell.Template = template;
                    cell.Tag = row * 8 + column;
                    cell.Click += Cell_Click;
                    Grid.SetRow(cell, row);
                    Grid.SetColumn(cell, column + 1);
                    cells[row, column] = cell;
                    BoardGrid.Children.Add(cell);
                }
            }
            RefreshBoard();
        }

        private void AddLabel(string text, int row, int column)
        {
            TextBlock label = new TextBlock
            {
                Text = text,
                HorizontalAlignment = HorizontalAlignment.Center,
                VerticalAlignment = VerticalAlignment.Center
            };
            Grid.SetRow(label, row);
            Grid.SetColumn(label, column);
            BoardGrid.Children.Add(label);
        }

        private void RefreshBoard()
        {
            int status = NativeChess.GetGameStatus();
            string player = NativeChess.GetTurn() == 1 ? "белых" : "чёрных";
            if (status == 2)
                TurnText.Text = NativeChess.GetTurn() == 1 ? "Мат. Победили чёрные!" : "Мат. Победили белые!";
            else if (status == 3)
                TurnText.Text = "Ничья: пат";
            else if (status == 4)
                TurnText.Text = "Ничья: недостаточно фигур";
            else if (status == 5)
                TurnText.Text = "Ничья по соглашению";
            else
                TurnText.Text = (status == 1 ? "Шах! Ход " : "Ход ") + player;
            DrawButton.IsEnabled = NativeChess.CanOfferDraw() == 1;
            for (int row = 0; row < 8; row++)
            {
                for (int column = 0; column < 8; column++)
                {
                    int piece = NativeChess.GetPiece(row, column);
                    cells[row, column].Content = PieceSymbol(piece);
                    cells[row, column].ToolTip = null;
                    bool selected = row == selectedRow && column == selectedColumn;
                    cells[row, column].Background = selected ? Brushes.Gold :
                        (row + column) % 2 == 0 ? Brushes.Bisque : Brushes.Sienna;
                }
            }
        }

        private static string PieceSymbol(int piece)
        {
            string[] white = { "", "♙", "♘", "♗", "♖", "♕", "♔" };
            string[] black = { "", "♟", "♞", "♝", "♜", "♛", "♚" };
            return piece >= 0 ? white[piece] : black[-piece];
        }

        private bool TryMove(int row, int column)
        {
            if (NativeChess.NeedsPromotion(selectedRow, selectedColumn, row, column) == 0)
                return NativeChess.MovePiece(selectedRow, selectedColumn, row, column) == 1;

            int promotion = ChoosePromotion();
            if (promotion == 0)
                return false;
            return NativeChess.MovePieceWithPromotion(selectedRow, selectedColumn, row, column, promotion) == 1;
        }

        private int ChoosePromotion()
        {
            int choice = 0;
            Window dialog = new Window
            {
                Title = "Превращение пешки",
                Owner = this,
                WindowStartupLocation = WindowStartupLocation.CenterOwner,
                SizeToContent = SizeToContent.WidthAndHeight,
                ResizeMode = ResizeMode.NoResize,
                ShowInTaskbar = false
            };
            StackPanel panel = new StackPanel { Margin = new Thickness(16) };
            string[] names = { "Ферзь", "Ладья", "Слон", "Конь" };
            int[] pieces = { 5, 4, 3, 2 };
            for (int i = 0; i < names.Length; i++)
            {
                int value = pieces[i];
                Button button = new Button
                {
                    Content = names[i], Width = 170, Height = 36,
                    Margin = new Thickness(0, 4, 0, 4)
                };
                button.Click += (sender, e) =>
                {
                    choice = value;
                    dialog.DialogResult = true;
                };
                panel.Children.Add(button);
            }
            dialog.Content = panel;
            dialog.ShowDialog();
            return choice;
        }

        private void NewGame_Click(object sender, RoutedEventArgs e)
        {
            NativeChess.ResetGame();
            selectedRow = -1;
            selectedColumn = -1;
            RefreshBoard();
        }

        private void Menu_Click(object sender, RoutedEventArgs e)
        {
            Close();
        }

        private void Draw_Click(object sender, RoutedEventArgs e)
        {
            if (NativeChess.OfferDraw() == 0)
                return;
            string opponent = NativeChess.GetTurn() == 1 ? "Чёрные" : "Белые";
            bool accept = MessageBox.Show(this, opponent + ", принять ничью?",
                "Предложение ничьей", MessageBoxButton.YesNo) == MessageBoxResult.Yes;
            NativeChess.RespondToDraw(accept ? 1 : 0);
            if (accept)
            {
                selectedRow = -1;
                selectedColumn = -1;
            }
            RefreshBoard();
        }

        private void Cell_Click(object sender, RoutedEventArgs e)
        {
            if (NativeChess.GetGameStatus() >= 2)
                return;
            int index = (int)((Button)sender).Tag;
            int row = index / 8;
            int column = index % 8;
            int piece = NativeChess.GetPiece(row, column);
            bool ownPiece = Math.Sign(piece) == NativeChess.GetTurn();

            if (selectedRow != -1)
            {
                if (row == selectedRow && column == selectedColumn)
                {
                    selectedRow = -1;
                    selectedColumn = -1;
                }
                else if (TryMove(row, column))
                {
                    selectedRow = -1;
                    selectedColumn = -1;
                }
                else if (ownPiece)
                {
                    selectedRow = row;
                    selectedColumn = column;
                }
            }
            else if (ownPiece)
            {
                selectedRow = row;
                selectedColumn = column;
            }
            RefreshBoard();
        }
    }
}

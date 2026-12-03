using Avalonia.Controls;
using Avalonia.Interactivity;

namespace MotorControlGUI;

public partial class MainWindow : Window
{
    public MainWindow()
    {
        InitializeComponent();
    }

    public void Test_Click(object? sender, RoutedEventArgs e)
    {
        RPMText.Text = "20 RPM";
    }
}
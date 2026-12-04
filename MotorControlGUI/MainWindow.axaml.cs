using Avalonia.Controls;
using Avalonia.Interactivity;
using System.IO.Ports;
using System.Threading.Tasks;
using System;
namespace MotorControlGUI;

public partial class MainWindow : Window
{
    private static String[] stateNames = {"IDLE", "RUNNING", "FAULT"};
    public MainWindow()
    {
        InitializeComponent();
    }

    public void Test_Click(object? sender, RoutedEventArgs e)
    {
        try
        {
            using SerialPort port = new SerialPort("/dev/cu.usbserial-0001", 115200);

            port.ReadTimeout = 2000;
            port.Open();

            // Grab all the info and sperate it to be able to display on GUI 
            string data = port.ReadLine().Trim();

            string[] values = data.Split(',');

            float targetRPM = float.Parse(values[0]);
            float latestRPM = float.Parse(values[1]);
            float latestDutyCycle = float.Parse(values[2]);
            int state = int.Parse(values[3]);

            string motorState = stateNames[state];

            // Display transmitted info
            RPMText.Text =
                "Target RPM: " + targetRPM + "\n" +
                "Actual RPM: " + latestRPM + "\n" +
                "PWM: " + latestDutyCycle + "%\n" +
                "State: " + motorState + "\n";

        }
        catch(Exception ex)
        {
            RPMText.Text = ex.Message;
        }
    }
}
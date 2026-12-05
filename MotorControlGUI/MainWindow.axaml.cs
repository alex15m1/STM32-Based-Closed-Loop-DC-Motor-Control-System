using Avalonia.Controls;
using Avalonia.Interactivity;
using System.IO.Ports;
using System.Threading.Tasks;
using System;
using System.Data.Common;
using System.Reflection;
namespace MotorControlGUI;

public partial class MainWindow : Window
{
    private bool keepReading = false;
    private static String[] stateNames = {"IDLE", "RUNNING", "FAULT"};
    private SerialPort port = new SerialPort("/dev/cu.usbserial-0001", 115200);
    public MainWindow()
    {
        InitializeComponent();
    }

    public async void Start_Click(object? sender, RoutedEventArgs e)
    {
        try
        {
            if(!port.IsOpen)
            {
                port.ReadTimeout = 2000;
                port.Open();
            }
            // Send the actionKey to the STM32 MCU
            port.Write("A");

            // If already reading values, dont run method twice
            if (keepReading)
            {
                return;
            }
            keepReading = true;
            CurrentTitle.Text = "Current Motor Information" + "\n";

            // Continuously read new values for motor info
            while(keepReading)
            {
                // Grab all the info and seperate it to be able to display on GUI
                string data = await Task.Run(port.ReadLine);
                if(!keepReading)
                {
                    break;
                }
                data = data.Trim();
                string[] values = data.Split(',');

                float targetRPM = float.Parse(values[0]);
                float latestRPM = float.Parse(values[1]);
                float latestDutyCycle = float.Parse(values[2]);
                int state = int.Parse(values[3]);
                string motorState = stateNames[state];
                string fault = "None";

                if(state == 2)
                {
                    fault = "Detected";
                }
                

                // Display transmitted info
                RPMText.Text =
                    "Target RPM: " + targetRPM + "\n" +
                    "Actual RPM: " + latestRPM + "\n" +
                    "PWM: " + latestDutyCycle + "%\n" +
                    "State: " + motorState + "\n" + 
                    "Fault: " + fault + "\n";
            }

            keepReading = false;

        }
        catch(Exception ex)
        {
            RPMText.Text = ex.Message;
            keepReading = false;
        }
    }

    public void Stop_Click(object? sender, RoutedEventArgs e)
    {
        keepReading = false;
        
        CurrentTitle.Text = 
            "Welcome to the STM32 Motor Control System" + "\n" +
            "Press \"Start\" to begin displaying motor information";
        RPMText.Text = "";
        try
        {
            if (port.IsOpen)
            {
                port.Write("B");
            }
        }
        catch (Exception ex)
        {
            RPMText.Text = ex.Message;
        }
    }


}
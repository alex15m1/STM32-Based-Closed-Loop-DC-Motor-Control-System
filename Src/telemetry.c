#include "telemetry.h"
#include "motor.h"
#include "main.h"
#include <stdio.h>
#include <string.h>

// Use the UART peripheral variable from main.c
extern UART_HandleTypeDef huart2;


// Function that sends printf output to SWV ITM Data Console
int __io_putchar(int ch)
{
    ITM_SendChar(ch);

    return ch;
}

// Send messages to display through SWV ITM Data Console and through UART
void Telemetry_Init(void)
{
    printf("STM32 Motor Control initialized\n");

    char message[] = "Hello from STM32!\r\n";

    HAL_UART_Transmit(
        &huart2,
        (uint8_t *)message,
        strlen(message),
        HAL_MAX_DELAY);
}

// If there is new data on Motor status/speed
// send it through UART and the SWV ITM Data Console
void Telemetry_Update(void)
{
    if (rpmReady)
    {
    	// Disable interrupts so all variables are safely copied
        __disable_irq();

        // Save all current info on motor state
        MotorState latestState = motorState;
        float latestRPM = rpm;
        float latestDutyCycle = dutyCycle;

        // Change rpmReady to signify no new data is available
        rpmReady = 0;

        __enable_irq();

        char message[128];

        snprintf(message, sizeof(message), "%.2f,%.2f,%.2f,%d\r\n",
            targetRPM, latestRPM, latestDutyCycle, latestState);

        // Transmit the new info to external terminal
        HAL_UART_Transmit(&huart2, (uint8_t *)message, strlen(message), 100);

        printf("%s", message);
    }
}

void Telemetry_Receive(void)
{
	uint8_t actionKey;

	// Check if UART has received any data
	    if (__HAL_UART_GET_FLAG(&huart2, UART_FLAG_RXNE))
	    {
	        if (HAL_UART_Receive(&huart2, &actionKey, 1, 0) == HAL_OK)
	        {
	            if (actionKey == 'A')
	            {
	                Request_Motor_Start();
	            }
	            else if (actionKey == 'B')
	            {
	                Request_Motor_Stop();
	            }
	        }
	    }

}

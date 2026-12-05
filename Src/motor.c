#include "motor.h"
#include "encoder.h"
#include "pid.h"
#include <stdio.h>
#include <math.h>

extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim4;

volatile MotorState motorState = IDLE;

volatile float rpm = 0.0f;
volatile float dutyCycle = 0.0f;
volatile uint8_t rpmReady = 0;

float targetRPM = 20.0f;

static GPIO_PinState previousButtonState = GPIO_PIN_RESET;

static uint32_t stallCounter = 0;

static volatile char actionKey = 0;

void Request_Motor_Start(void)
{
	actionKey = 'A';
}

void Request_Motor_Stop(void)
{
	actionKey = 'B';
}

// Function to initialize PWM and set direction for motor
void Motor_Init(void)
{
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_13, GPIO_PIN_RESET);

    if (HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1) != HAL_OK)
    {
        Error_Handler();
    }

    printf("PWM initialized without error.\n");

    __HAL_TIM_CLEAR_FLAG(&htim2, TIM_FLAG_UPDATE);

    if (HAL_TIM_Base_Start_IT(&htim2) != HAL_OK)
    {
        Error_Handler();
    }
}

// Function to detect button press and then set motor to correct state
void Motor_HandleButton(void)
{
	// Detect starting position for B1 button
    GPIO_PinState currentButtonState = HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin);

    // Detect a full button Press
    if (currentButtonState == GPIO_PIN_SET &&
        previousButtonState == GPIO_PIN_RESET)
    {
        HAL_Delay(20);

        if (HAL_GPIO_ReadPin(B1_GPIO_Port, B1_Pin) == GPIO_PIN_SET)
        {
            __disable_irq();

            switch (motorState)
            {
                case IDLE:
                    motorState = RUNNING;
                    break;

                case RUNNING:
                    motorState = IDLE;
                    break;

                case FAULT:
                    motorState = IDLE;
                    break;
            }

            PID_Reset();

            dutyCycle = 0.0f;
            stallCounter = 0;

            __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);

            __enable_irq();
        }
    }

    previousButtonState = currentButtonState;
}

// Update motor speed, check for faults, and regulate PWM output.
void Motor_Update(void)
{
	char key = actionKey;

	actionKey = 0;

	if(key == 'A' && motorState == IDLE)
	{
		PID_Reset();
		stallCounter = 0;
		dutyCycle = 0;
		motorState = RUNNING;
	}
	else if(key == 'B' && motorState == RUNNING)
	{
		PID_Reset();
		stallCounter = 0;
		dutyCycle = 0;
		motorState = IDLE;

		__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);

	}




	// Get the current RPM from encoder feedback
    rpm = Encoder_GetRPM();

    // Make sure the motor is stopped when state is not RUNNING
    if (motorState != RUNNING)
    {
        dutyCycle = 0.0f;

        __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);

        rpmReady = 1;

        return;
    }

    // Detect stalled motor or missing encoder feedback
    if (dutyCycle >= 30.0f && fabsf(rpm) < 1.0f)
    {
        stallCounter++;


        // Trigger a fault if stall counter reaches 20
        // Equivalence of 2 seconds straight of stallCounters
        if (stallCounter >= 20)
        {
            motorState = FAULT;
        }
    }
    else
    {
        stallCounter = 0;
    }

    // Detect motor being significantly over desired target speed
    if (fabsf(rpm) > targetRPM * 1.5f)
    {
        motorState = FAULT;
    }

    // Stop motor if a fault occurs
    if (motorState == FAULT)
    {
        dutyCycle = 0.0f;
        stallCounter = 0;

        PID_Reset();

        __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, 0);

        rpmReady = 1;

        return;
    }

    // Calculate new duty cycle
    dutyCycle = PID_Update(targetRPM, rpm);

    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, (uint32_t)(dutyCycle * 84.0f));

    rpmReady = 1;
}

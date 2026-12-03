#include "pid.h"

// PID variables used to tune PID controller
static float Kp = 0.8f; // Represents current error
static float Ki = 0.3f; // Represents accumulate error
static float Kd = 0.01f; // Represents current change in error

static float integral = 0.0f;
static float previousError = 0.0f;


// Function to reset PID controller to initial state
void PID_Reset(void)
{
	integral = 0.0f;
	previousError = 0.0f;
}

// Calculate the required duty cycle to maintain the target RPM
float PID_Update(float targetRPM, float rpm)
{

	float error = targetRPM - rpm;

	// Calculate rate of change in error measured every 100ms
	float derivative = (error - previousError) / 0.1f;

	// Accumulate error
	integral += error * 0.1f;

	// Limit accumulated error
	if(integral > 100.0f / Ki)
	{
		integral = 100.0f / Ki;
	}
	else if(integral < 0.0f)
	{
		integral = 0.0f;
	}

	// Calculate new dutyCycle with these Proportional, integral, and derivative variables
	float dutyCycle = (Kp * error) + (Ki * integral) + (Kd * derivative);

	// Limit dutyCycle values
	if(dutyCycle > 100.0f)
	{
		dutyCycle = 100.0f;
	}
	else if(dutyCycle < 0.0f)
	{
		dutyCycle = 0.0f;
	}

	previousError = error;

	return dutyCycle;
}

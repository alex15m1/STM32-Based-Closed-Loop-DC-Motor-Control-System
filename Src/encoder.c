#include "encoder.h"
#include "main.h"

extern TIM_HandleTypeDef htim3;

static uint16_t previousEncoderCount = 0;


void Encoder_Init(void)
{
	// Start the encoder and set previous count to the
	// start count when encoder is initialized
	HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);

	previousEncoderCount = __HAL_TIM_GET_COUNTER(&htim3);


}

float Encoder_GetRPM(void)
{
	// Grab current encoder count and calculate change in encoder count
	uint16_t currentEncoderCount = __HAL_TIM_GET_COUNTER(&htim3);

	int32_t changeInEncoderCount = (int32_t)currentEncoderCount -
								   (int32_t)previousEncoderCount;

	// Account for wrap around in encoder count
	// Correct the underflow when counting down past 0
	if(changeInEncoderCount > 32767)
	{
		changeInEncoderCount -= 65536;
	}
	// Correct the overflow when counting up past 65535
	else if(changeInEncoderCount < -32768)
	{
		changeInEncoderCount += 65536;
	}

	// Calculate RPM
	float revolutions = (float)changeInEncoderCount / 6533.0f;

	float rpm = (revolutions / 0.1f) * 60.0f;

	previousEncoderCount = currentEncoderCount;

	return rpm;
}

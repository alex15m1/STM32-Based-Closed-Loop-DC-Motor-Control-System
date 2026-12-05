#ifndef MOTOR_H
#define MOTOR_H

#include "main.h"

typedef enum
{
	IDLE,
	RUNNING,
	FAULT
} MotorState;

extern volatile MotorState motorState;
extern volatile float rpm;
extern volatile float dutyCycle;
extern volatile uint8_t rpmReady;

extern float targetRPM;

void Motor_Init(void);
void Motor_HandleButton(void);
void Motor_Update(void);
void Request_Motor_Start(void);
void Request_Motor_Stop(void);

#endif

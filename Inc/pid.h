#ifndef PID_H
#define PID_H

void PID_Reset(void);

float PID_Update(float targetRPM, float rpm);

#endif

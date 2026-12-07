#ifndef MOTOR_H
#define MOTOR_H
#include "display_manager.h"

typedef void (*MotorStatusCallback) (int floor, ElevatorDirection dir);
typedef void (*MotorTickCallback) ();

void setupMotor(int pin1, int pin2, int s1, int s2, int s3, MotorStatusCallback callback, MotorTickCallback tickCb = nullptr);
int  initMotor(int currentLevel, int desiredLevel);
void stopMotor();

#endif
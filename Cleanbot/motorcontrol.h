#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#include <Arduino.h>

// speed is a PWM value from 0 (stopped) to 255 (full speed)
void setupMotors();
void moveForward(int speed);
void moveBackward(int speed);
void turnRight(int speed);  // Spin in place: left wheel forward, right wheel back
void turnLeft(int speed);   // Spin in place: right wheel forward, left wheel back
void stopMotors();

#endif

#include "motorcontrol.h"

#include "Config.h"

// Sets all four motor driver inputs in one place
static void setMotorOutputs(int leftFwd, int leftBack, int rightFwd, int rightBack) {
  analogWrite(LEFT_FORWARD_PIN, leftFwd);
  analogWrite(LEFT_BACKWARD_PIN, leftBack);
  analogWrite(RIGHT_FORWARD_PIN, rightFwd);
  analogWrite(RIGHT_BACKWARD_PIN, rightBack);
}

void setupMotors() {
  pinMode(LEFT_FORWARD_PIN, OUTPUT);
  pinMode(LEFT_BACKWARD_PIN, OUTPUT);
  pinMode(RIGHT_FORWARD_PIN, OUTPUT);
  pinMode(RIGHT_BACKWARD_PIN, OUTPUT);
  stopMotors();  // Start with motors off
}

void moveForward(int speed) {
  setMotorOutputs(speed, 0, speed, 0);
}

void moveBackward(int speed) {
  setMotorOutputs(0, speed, 0, speed);
}

void turnRight(int speed) {
  setMotorOutputs(speed, 0, 0, speed);
}

void turnLeft(int speed) {
  setMotorOutputs(0, speed, speed, 0);
}

void stopMotors() {
  setMotorOutputs(0, 0, 0, 0);
}

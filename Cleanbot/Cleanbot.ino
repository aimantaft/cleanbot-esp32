// Cleanbot: ESP32 cleaning robot
// Reads an ultrasonic and an IR distance sensor, reports close obstacles to
// Firebase, then runs a short motor test pattern.

#include "Config.h"
#include "Sensor.h"
#include "firebase.h"
#include "motorcontrol.h"

void setup() {
  Serial.begin(115200);

  setupSensors();
  setupMotors();
  connectWiFi();  // Robot still runs if this fails; data just isn't sent
}

// Returns true if a reading is valid (not 0) and closer than the detection range
static bool isClose(float distanceCm) {
  return distanceCm > 0 && distanceCm < DETECTION_RANGE_CM;
}

void loop() {
  // ----- Sensor handling -----
  float ultrasonic = getUltrasonicDistance();
  float irDistance = getIRDistance();
  printSensorReadings(ultrasonic, irDistance);

  if (isClose(ultrasonic) || isClose(irDistance)) {
    sendSensorData(ultrasonic, irDistance);
    delay(DETECTION_COOLDOWN_MS);
  }

  // ----- Motor control demo -----
  Serial.println("Both motors moving FORWARD");
  moveForward(DEFAULT_SPEED);
  delay(2000);

  Serial.println("Both motors moving BACKWARD");
  moveBackward(DEFAULT_SPEED);
  delay(2000);

  Serial.println("Turning RIGHT (left forward, right backward)");
  turnRight(TURN_SPEED);
  delay(1000);

  Serial.println("Turning LEFT (right forward, left backward)");
  turnLeft(TURN_SPEED);
  delay(1000);

  Serial.println("Stopping all motors");
  stopMotors();
  delay(1000);
}

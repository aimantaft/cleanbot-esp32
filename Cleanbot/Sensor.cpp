#include "Sensor.h"

#include <math.h>

#include "Config.h"

#define ULTRASONIC_TIMEOUT_US 30000  // About 5 m round trip
#define SPEED_OF_SOUND_CM_PER_US 0.034

void setupSensors() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
}

float getUltrasonicDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, ULTRASONIC_TIMEOUT_US);
  if (duration == 0) return 0;  // Timed out: nothing in range

  return duration * SPEED_OF_SOUND_CM_PER_US / 2;  // There and back, so halve it
}

float getIRDistance() {
  int raw = analogRead(IR_SENSOR_PIN);
  float voltage = raw * (3.3 / 4095.0);
  if (voltage < 0.4) return 0;  // Too far to measure
  return 29.988 * pow(voltage, -1.173);  // Calibrated formula
}

void printSensorReadings(float ultrasonic, float ir) {
  Serial.print("Ultrasonic: ");
  Serial.print(ultrasonic);
  Serial.print(" cm | IR: ");
  Serial.print(ir);
  Serial.println(" cm");
}

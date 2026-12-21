#ifndef SENSOR_H
#define SENSOR_H

#include <Arduino.h>

void setupSensors();

// Distance in cm. Returns 0 when nothing echoes back within about 5 m
// (no obstacle in range), so treat 0 as "no reading", not "touching".
float getUltrasonicDistance();

// Distance in cm from the analog IR sensor. Returns 0 when nothing is close
// enough to measure.
float getIRDistance();

void printSensorReadings(float ultrasonic, float ir);

#endif

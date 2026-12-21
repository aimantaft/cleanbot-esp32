#ifndef FIREBASE_H
#define FIREBASE_H

#include <Arduino.h>

// Connects to Wi-Fi. Returns false if it could not connect within WIFI_TIMEOUT_MS.
bool connectWiFi();

// Reads cleanbot/power from Firebase. Returns true only if it is set to true.
// Not called by the main sketch yet.
bool getPowerStatus();

// Writes the latest readings to cleanbot/sensor_data in Firebase.
void sendSensorData(float ultrasonic, float ir);

#endif

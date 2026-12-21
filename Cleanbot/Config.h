#ifndef CONFIG_H
#define CONFIG_H

// Wi-Fi password and Firebase URLs live in secrets.h (not uploaded to GitHub)
#include "secrets.h"

// ---------- Sensor pins ----------
#define TRIG_PIN 12          // Ultrasonic trigger
#define ECHO_PIN 14          // Ultrasonic echo
#define IR_SENSOR_PIN 34     // Analog IR distance sensor
#define IR_RECEIVER_PIN 35   // Reserved for an IR remote receiver (not used yet)
#define LED_PIN 25

// ---------- Motor driver pins ----------
#define LEFT_FORWARD_PIN 26
#define LEFT_BACKWARD_PIN 27
#define RIGHT_FORWARD_PIN 32
#define RIGHT_BACKWARD_PIN 33

// ---------- Speeds (0-255 PWM) ----------
#define DEFAULT_SPEED 150    // Medium speed
#define TURN_SPEED 100       // Slower for smoother turns

// ---------- Behaviour ----------
#define DETECTION_RANGE_CM 50       // Obstacle closer than this is reported
#define DETECTION_COOLDOWN_MS 2500  // Pause after reporting an obstacle
#define WIFI_TIMEOUT_MS 20000       // Give up connecting to Wi-Fi after 20 s
#define POWER_CHECK_INTERVAL 5000   // For getPowerStatus() if you enable it

#endif

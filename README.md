# Cleanbot (ESP32 cleaning robot)

An ESP32 robot with two DC motors, an ultrasonic sensor and an IR distance
sensor. When something comes within 50 cm, it sends the readings to Firebase
Realtime Database. The main loop also runs a short motor test pattern
(forward, backward, turn right, turn left, stop).

## Folder layout

```
Cleanbot/
  Cleanbot.ino          main sketch (setup + loop)
  Config.h              pins, speeds and timing
  secrets.example.h     template for your Wi-Fi and Firebase details
  secrets.h             your real details (not uploaded, see .gitignore)
  Sensor.h / .cpp       ultrasonic + IR distance readings
  motorcontrol.h / .cpp motor driver functions
  firebase.h / .cpp     Wi-Fi connection and Firebase reads/writes
```

## Hardware and wiring

| Part | ESP32 pin |
|---|---|
| Ultrasonic (HC-SR04) TRIG / ECHO | 12 / 14 |
| IR distance sensor (analog, e.g. Sharp) | 34 |
| IR remote receiver (reserved, not used yet) | 35 |
| LED | 25 |
| Motor driver: left forward / backward | 26 / 27 |
| Motor driver: right forward / backward | 32 / 33 |

The motor pins drive a dual H-bridge such as an L298N or L9110S.

> The HC-SR04 echo pin outputs 5 V. Use a voltage divider (or a 3.3 V sensor)
> so it doesn't damage the ESP32.

## Software

- Arduino IDE with the **esp32 board package by Espressif, version 2.0.11 or newer** (needed for `analogWrite`)
- No extra libraries: `WiFi` and `HTTPClient` come with the ESP32 package

## Setup

1. Copy `Cleanbot/secrets.example.h` to `Cleanbot/secrets.h` and fill in your Wi-Fi name, password and Firebase URLs.
2. Open `Cleanbot/Cleanbot.ino` in the Arduino IDE.
3. Select your ESP32 board and port, then upload.
4. Open the Serial Monitor at 115200 baud.

## Firebase data

| Path | Written by | Contents |
|---|---|---|
| `cleanbot/sensor_data` | robot | `{ "ultrasonic": cm, "ir": cm, "timestamp": ms since boot }` |
| `cleanbot/power` | you / app | `true` or `false`. Read by `getPowerStatus()`, which the sketch doesn't call yet |

The URLs have no auth token, so your database rules must allow these reads and
writes. Lock the rules down before sharing the project publicly.

A reading of `0` means "nothing detected in range", not "0 cm away".

## Ideas for next steps

- Call `getPowerStatus()` every `POWER_CHECK_INTERVAL` ms in `loop()` so the app can switch the robot on and off.
- Use the obstacle readings to steer away instead of the fixed test pattern.

## Screenshots

_Add photos of the robot and screenshots of the Firebase data here._

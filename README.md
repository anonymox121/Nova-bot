# Nova Bot

![Nova Bot](IMG_20260221_200611_782.jpg)

A four-wheel Arduino robot car with obstacle avoidance, Bluetooth control and voice control.

## Parts
- Arduino Uno
- L293D motor driver shield
- 4 DC gear motors and wheels
- HC-SR04 ultrasonic sensor
- SG90 servo
- HC-05 or HC-06 Bluetooth module
- Battery holder and batteries
- Switch, jumper wires and chassis board

## Specifications
- Motor speed: 170 out of 255
- Obstacle distance: 15 cm
- Bluetooth baud rate: 9600

## How it works
In obstacle mode it drives forward. When something is within 15 cm, it reverses, looks left and right, and turns to the side with more space.

## Wiring
- Motors: M1 to M4 on the shield
- Sensor: Echo to A0, Trig to A1
- Servo: pin 10
- Bluetooth: TX to pin 0, RX to pin 1

## Choosing a mode
Only one mode runs at a time. In `loop()` in `Nova-bot.ino`, remove `//` from the mode you want, put `//` before the others, and upload again.

## Using the app
App: **Arduino Bluetooth Control** (Android). Pair HC-05 or HC-06 (PIN 1234 or 0000), then connect.

- **Bluetooth mode:** in Terminal, send F, B, L, R or S (stop).
- **Voice mode:** in Voice Control, tap Edit and add forward = ^, back = -, left = <, right = >, stop = *

## Upload tip
Unplug the Bluetooth TX/RX wires while uploading, then reconnect them.

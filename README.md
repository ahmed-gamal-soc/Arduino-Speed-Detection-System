# Arduino Speed Detection System

An Arduino speed detector built around two IR sensors, an I2C LCD and a buzzer. It measures how long a vehicle takes to travel between two sensors and shows the speed in km/h.

## How it works

- Two IR sensors sit 0.2 m apart on pins 2 and 3, both read through hardware interrupts on the falling edge, so each pass is timestamped in microseconds.
- When the second sensor triggers after the first, the sketch computes speed as distance divided by the time between the two triggers, then converts it to km/h.
- Speed and a status line go to a 16x2 I2C LCD at address 0x27.
- Above 5 km/h the buzzer sounds and the LCD shows "OVER SPEED!". Otherwise it shows "Normal Speed".

## Hardware

- Arduino Uno
- 2 x IR obstacle sensors, on pins 2 and 3
- 16x2 I2C LCD, address 0x27
- Buzzer on pin 11

## Files

- `Arduino-Speed-Detection-System.ino` - the sketch.
- `wiring-diagram.jpg` - the wiring in Tinkercad: Uno, breadboard, both IR sensors, the LCD and the buzzer.
- `prototype.jpg` - the built prototype in its housing.

## Limits

- The sensors are 0.2 m apart, so the timing window is very short and a single reading is noisy.
- It measures one pass at a time and does not identify vehicles.
- A pass that triggers only one sensor is ignored.

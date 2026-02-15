# Arduino Sensor Kit & IR Turret Integration

## Project Overview
This project involves integrating a sensor kit with an IR turret, likely controlled by an Arduino-compatible microcontroller (e.g., ESP32 or Arduino AVR). The primary goal is to develop various functionalities, from basic sensor input/output to advanced applications like a joystick-controlled turret and a sentry mode.

Key components and technologies include:
*   **Microcontroller:** Arduino-compatible board (ESP32/CrunchLabs Brain or Arduino AVR).
*   **Sensors:** A wide array of sensors such as 18B20 Temperature, SMM RGB LED, 5V Relay, ADXL345 Accelerometer, Alcohol Sensor, Button, Capacitive Touch, Crash, DHT11 Temperature/Humidity, Digital IR Receiver/Transmitter, Digital Tilt, Double-color LED, Hall Magnetic, Joystick, Knock, LM35 Temperature, Laser Head, Line Tracking, MQ-2 Gas, Magical Light Cup, Microphone Sound, Obstacle Avoidance, PIR Motion, Passive Buzzer, Photo Interrupter, Photoresistor, Potentiometer, Pulse Rate Monitor, RGB LED, Reed Switch, Rotary Encoder, TEMT6000 Light, Thermistor, and Ultrasonic Sensor.
*   **Actuators:** IR Turret with servos and firing mechanism.
*   **Development Environment:** Arduino IDE or compatible CLI for compiling and uploading sketches.

The project is structured into phases, starting with baseline setup and verification, moving to core I/O, advanced sensing, and finally, integration projects combining multiple components.

## Building and Running

### Diagnostic Sketch (`diagnostic.ino`)
The `diagnostic.ino` sketch is used to test the functionality of buttons, switches, and analog inputs (like a joystick) connected to the Arduino board.

**To build and run `diagnostic.ino`:**
1.  Open `diagnostic.ino` in the Arduino IDE or your preferred Arduino development environment.
2.  Select the correct board (e.g., ESP32 Dev Module, Arduino Uno) and port from the `Tools` menu.
3.  Compile and upload the sketch to your board.
4.  Open the Serial Monitor (Baud rate: 9600) to observe output when interacting with connected buttons, switches, or analog sensors (A0, A1).

### Main Project (Refer to `start.md`)
The main project plan is outlined in `start.md`. It mentions `stock.ino` for turret verification, which would also be compiled and uploaded in a similar manner. Specific build and run instructions for the various integration projects will depend on the phase and the specific sketch being developed.

**General steps for other project sketches:**
1.  Identify the relevant `.ino` file for the phase or integration project you are working on.
2.  Open the `.ino` file in the Arduino IDE.
3.  Select the appropriate board and port.
4.  Compile and upload the sketch.
5.  Monitor serial output or physical component behavior as required.

## Development Conventions
*   **Codebase:** Primarily C++ for Arduino sketches (`.ino` files).
*   **IDE:** Arduino IDE or PlatformIO are the expected development environments.
*   **Serial Communication:** The `diagnostic.ino` utilizes `Serial.begin(9600)` for debugging and output. This baud rate should be used when opening the Serial Monitor.
*   **Pin Modes:** Input pins are typically configured with `INPUT_PULLUP` to prevent floating signals, especially for buttons/switches connected to ground when pressed.
*   **Platform Specifics:** The code includes `#if defined(ESP32)` and `#elif defined(__AVR__)` directives to handle differences between ESP32 and AVR-based Arduino boards, particularly concerning pin usage for internal flash memory on ESP32.
*   **Documentation:** `start.md` serves as the primary project plan and documentation outlining phases, components, and goals.
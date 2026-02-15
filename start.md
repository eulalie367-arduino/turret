research arduino
    KOyes 2 key1 keyes keyes SENSORS INCLUDED: > 18B20 Temperature Sensor )3 Watt LED Module > SMM RGB LED Module > 5V Relay ) ADXL345 Three Axis Acceleration Module ) Active Buzzer Module > Analog Alcohol Sensor > Button Sensor > Capacitive Touch Sensor > Crash Sensor > DHT11 Temperature and Humidity Sensor Digital IR Receiver Module Digital IR Transmitter Module > Digital Tilt Sensor > Double-color LED Module >Hall Magnetic Sensor ) Joystick Module ) Knock Sensor Module )LM35 Temperature Sensor > Laser Head Sensor Module > Line Tracking Module ) MQ-2 Gas Sensor > Magical Light Cup Sensor > Microphone Sound Sensor > Obstacle Avoidance Sensor ) PIR Motion Sensor > Passive Buzzer Module > Photo Interrupter Module > Photoresistor Sensor > Potentiometer Module > Pulse Rate Monitor > RGB LED Module > Reed Switch > Rotary Encoder Module >TEMT6000 Light Sensor ) Thermistor Sensor > Ultrasonic Sensor KER

    Current materials:
    https://ide.crunchlabs.com/editor/ir-turret/3/stock.ino

## Project Plan: Sensor Kit & IR Turret Integration

### Phase 1: Baseline & Setup
- [ ] **Turret Verification**: Flash the `stock.ino` to ensure the CrunchLabs turret servos and firing mechanism function correctly.
-   [ ] **Troubleshoot**: "On/Off" issue reported.
-   [ ] **Diagnostic**: Flash `diagnostic.ino` to test buttons and switches.
- [ ] **Inventory Check**: Organize the sensor kit components listed above.

### Phase 2: Core Inputs & Outputs
- [ ] **Visuals**: Test the **RGB LED** and **Laser Head Sensor**.
- [ ] **Inputs**: Interface the **Joystick Module** and **Button Sensor**.
- [ ] **Sound**: Create alerts using the **Active/Passive Buzzers**.

### Phase 3: Advanced Sensing
- [ ] **Distance**: Implement the **Ultrasonic Sensor** for range finding.
- [ ] **Motion**: Use the **PIR Motion Sensor** to detect presence.
- [ ] **Environment**: Read from **DHT11** and **Photoresistor**.

### Phase 4: Integration Projects
1.  **Joystick Controlled Turret**: Map the X/Y values from the Joystick Module to the turret's Pan/Tilt servos.
2.  **Sentry Mode**: Use the **PIR Sensor** or **Ultrasonic Sensor** to trigger the turret when an object gets too close.
3.  **Laser Sight**: Mount the **Laser Head Sensor** to the turret barrel for aiming.
4.  **IR Remote Control**: Use the **Digital IR Receiver** to control the turret with a standard remote.
5.  **Night Watch**: Use the **Photoresistor** to arm the turret only when it gets dark.
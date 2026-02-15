#include <Servo.h>

// Define servo pin assignments
#define SERVO_PIN_1 9
#define SERVO_PIN_2 10
#define SERVO_PIN_3 11 // Pin for the third servo, currently unused for arrow key control

Servo servo1;
Servo servo2;
Servo servo3; // Third servo object

int servoPos1 = 90; // Initial position for Servo 1
int servoPos2 = 90; // Initial position for Servo 2
int servoPos3 = 90; // Initial position for Servo 3

void setup() {
  Serial.begin(9600);
  Serial.println("USB Turret Control Sketch Started");
  Serial.println("Commands: U (Up), D (Down), L (Left), R (Right), C (Center)");

  servo1.attach(SERVO_PIN_1);
  servo2.attach(SERVO_PIN_2);
  servo3.attach(SERVO_PIN_3);

  // Set initial positions
  servo1.write(servoPos1);
  servo2.write(servoPos2);
  servo3.write(servoPos3);
}

void loop() {
  if (Serial.available()) {
    char command = Serial.read();
    int moveAmount = 5; // Degrees to move servo per command

    switch (command) {
      case 'U': // Move Servo 1 Up
        servoPos1 = constrain(servoPos1 + moveAmount, 0, 180);
        servo1.write(servoPos1);
        Serial.print("Servo 1 Up: "); Serial.println(servoPos1);
        break;
      case 'D': // Move Servo 1 Down
        servoPos1 = constrain(servoPos1 - moveAmount, 0, 180);
        servo1.write(servoPos1);
        Serial.print("Servo 1 Down: "); Serial.println(servoPos1);
        break;
      case 'L': // Move Servo 2 Left
        servoPos2 = constrain(servoPos2 + moveAmount, 0, 180);
        servo2.write(servoPos2);
        Serial.print("Servo 2 Left: "); Serial.println(servoPos2);
        break;
      case 'R': // Move Servo 2 Right
        servoPos2 = constrain(servoPos2 - moveAmount, 0, 180);
        servo2.write(servoPos2);
        Serial.print("Servo 2 Right: "); Serial.println(servoPos2);
        break;
      case 'C': // Center all servos
        servoPos1 = 90;
        servoPos2 = 90;
        servoPos3 = 90;
        servo1.write(servoPos1);
        servo2.write(servoPos2);
        servo3.write(servoPos3);
        Serial.println("Servos Centered");
        break;
      default:
        // Ignore unknown commands
        break;
    }
  }
}

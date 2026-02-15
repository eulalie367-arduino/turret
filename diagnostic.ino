/*
  Diagnostic Sketch
  Use this to test if your buttons/switches are working.
  
  INSTRUCTIONS:
  1. Flash this code to your board.
  2. Open Tools > Serial Monitor.
  3. Set baud rate to 9600.
  4. Press your buttons/switches and look for output.
  5. If testing Joystick, connect VRx to A0 and VRy to A1.
*/

void setup() {
  Serial.begin(9600);
  Serial.println("Diagnostic Mode Started");
  
  #if defined(ESP32)
    Serial.println("Board Detected: ESP32 (CrunchLabs Brain)");
  #elif defined(__AVR__)
    Serial.println("Board Detected: Arduino AVR (Uno/Nano)");
  #else
    Serial.println("Board Detected: Unknown");
  #endif
  
  // Set pins 2-12 as INPUT_PULLUP
  // This prevents floating signals if nothing is connected,
  // and detects when a switch connects a pin to GROUND.
  for (int i = 2; i <= 12; i++) {
    // SAFETY: Skip pins 6-11 on ESP32 as they are used for internal flash memory
    #if defined(ESP32)
      if (i >= 6 && i <= 11) continue;
    #endif
    pinMode(i, INPUT_PULLUP);
  }
  
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  // Heartbeat to show board is running (Blinks internal LED)
  digitalWrite(LED_BUILTIN, (millis() / 500) % 2);

  // Scan pins for activity
  for (int i = 2; i <= 12; i++) {
    // SAFETY: Skip pins 6-11 on ESP32
    #if defined(ESP32)
      if (i >= 6 && i <= 11) continue;
    #endif
    // If pin is LOW, it means it's connected to Ground (Button Pressed)
    if (digitalRead(i) == LOW) {
      Serial.print("Activity detected on Pin ");
      Serial.println(i);
      delay(200); // Simple debounce to prevent spamming
    }
  }

  // Check Analog inputs (Joystick/Sensors) on A0 & A1
  // Standard center value is ~512. We look for extremes.
  int valX = analogRead(A0);
  int valY = analogRead(A1);
  
  if (valX < 100 || valX > 900 || valY < 100 || valY > 900) {
    Serial.print("Analog Input - A0: "); Serial.print(valX);
    Serial.print(" A1: "); Serial.println(valY);
    delay(200);
  }
}
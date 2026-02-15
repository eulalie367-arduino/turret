import serial
import keyboard
import time
import sys
import configparser

# --- Configuration ---
CONFIG_FILE = 'config.ini'
SERIAL_PORT = None # Will be read from config
BAUD_RATE = 9600

# Adjust this if your servos move too fast or slow
KEY_PRESS_DELAY = 0.05 # seconds

# Read serial port from config file
config = configparser.ConfigParser()
if config.read(CONFIG_FILE):
    if 'Arduino' in config and 'serial_port' in config['Arduino']:
        SERIAL_PORT = config['Arduino']['serial_port']
    else:
        print(f"Error: '{CONFIG_FILE}' is missing '[Arduino]' section or 'serial_port' key.")
        print("Please run the setup script to configure the serial port.")
        sys.exit(1)
else:
    print(f"Error: Configuration file '{CONFIG_FILE}' not found.")
    print("Please run the setup script to configure the serial port.")
    sys.exit(1)

# --- Serial Communication Setup ---
try:
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
    time.sleep(2)  # Allow time for the Arduino to reset after connecting
    print(f"Connected to Arduino on {SERIAL_PORT}")
    print("Use arrow keys to control servos. Press 'C' to center. Press 'Esc' to exit.")
except serial.SerialException as e:
    print(f"Error: Could not open serial port {SERIAL_PORT}. Please check if Arduino is connected and the port is correct.")
    print(f"Details: {e}")
    sys.exit(1)

# --- Keyboard Control Loop ---
try:
    while True:
        command = None
        if keyboard.is_pressed('up'):
            command = 'U'
        elif keyboard.is_pressed('down'):
            command = 'D'
        elif keyboard.is_pressed('left'):
            command = 'L'
        elif keyboard.is_pressed('right'):
            command = 'R'
        elif keyboard.is_pressed('c'):
            command = 'C'
        elif keyboard.is_pressed('esc'):
            print("Exiting control script.")
            break

        if command:
            try:
                ser.write(command.encode())
                # print(f"Sent: {command}") # Uncomment for debugging
            except serial.SerialException as e:
                print(f"Serial write error: {e}")
                break # Exit if serial connection breaks
            time.sleep(KEY_PRESS_DELAY) # Prevent rapid-fire commands

        time.sleep(0.01) # Small delay to prevent busy-waiting

except Exception as e:
    print(f"An unexpected error occurred: {e}")
finally:
    if ser.is_open:
        ser.close()
        print("Serial port closed.")

# --- Instructions ---
# To run this script:
# 1. Install pyserial and keyboard libraries:
#    pip install pyserial keyboard
# 2. Make sure your Arduino is flashed with usb_control.ino and connected.
# 3. Update SERIAL_PORT variable above to match your Arduino's port.
# 4. Run this Python script:
#    python control_turret.py

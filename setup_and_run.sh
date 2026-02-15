#!/bin/bash

# --- Setup and Run Script for Arduino Turret Control ---

CONFIG_FILE="config.ini"
PYTHON_SCRIPT="control_turret.py"
ARDUINO_SKETCH="usb_control.ino"

echo "--- Setting up and running Arduino Turret Control ---"

# 1. Check for Python and pip
echo -e "
1. Checking for Python and pip..."
if command -v python3 &>/dev/null; then
    PYTHON_CMD="python3"
elif command -v python &>/dev/null; then
    PYTHON_CMD="python"
else
    echo "Error: Python not found. Please install Python 3."
    exit 1
fi

if ! command -v pip &>/dev/null && ! command -v pip3 &>/dev/null; then
    echo "Error: pip not found. Please install pip for Python."
    exit 1
fi
echo "Python found: $PYTHON_CMD"

# 2. Install/Update Python dependencies
echo -e "
2. Installing/Updating Python dependencies (pyserial, keyboard)..."
if command -v pip3 &>/dev/null; then
    pip3 install --upgrade pyserial keyboard
else
    pip install --upgrade pyserial keyboard
fi

# 3. Configure Serial Port
echo -e "
3. Configuring Arduino Serial Port..."

# Check if config.ini exists and has a serial port
if [ -f "$CONFIG_FILE" ]; then
    SERIAL_PORT=$(grep -A 1 "\[Arduino\]" "$CONFIG_FILE" | grep "serial_port" | cut -d '=' -f 2 | tr -d '[:space:]')
    if [ -n "$SERIAL_PORT" ]; then
        read -p "Current serial port configured as '$SERIAL_PORT'. Keep it? (y/N): " keep_port
        if [[ ! "$keep_port" =~ ^[yY]$ ]]; then
            SERIAL_PORT="" # Clear to prompt for new
        fi
    fi
fi

if [ -z "$SERIAL_PORT" ]; then
    echo "Please enter the serial port for your Arduino (e.g., COM3 on Windows, /dev/ttyACM0 on Linux, /dev/cu.usbmodemXXXX on macOS):"
    read -p "Arduino Serial Port: " USER_SERIAL_PORT
    SERIAL_PORT="$USER_SERIAL_PORT"
    echo -e "[Arduino]
serial_port = $SERIAL_PORT" > "$CONFIG_FILE"
    echo "Serial port '$SERIAL_PORT' saved to $CONFIG_FILE."
else
    echo "Using existing serial port '$SERIAL_PORT' from $CONFIG_FILE."
fi

# 4. Instructions for Arduino Sketch Upload
echo -e "
4. Arduino Sketch Upload Instructions:"
echo "Please ensure the '$ARDUINO_SKETCH' sketch is uploaded to your Arduino board."
echo "If you haven't done so, please open '$ARDUINO_SKETCH' in the Arduino IDE, select your board and port,"
echo "and click 'Upload'. You only need to do this once, or if you modify the sketch."
echo ""
echo "For advanced users with Arduino CLI installed, you can try (replace FQBN and port):"
echo "  arduino-cli compile --fqbn <YOUR_BOARD_FQBN> "$ARDUINO_SKETCH""
echo "  arduino-cli upload -p $SERIAL_PORT --fqbn <YOUR_BOARD_FQBN> "$ARDUINO_SKETCH""
echo ""
read -p "Press Enter to continue once the sketch is uploaded..."

# 5. Run the Python Control Script
echo -e "
5. Starting Python control script..."
# Ensure the script has execute permissions
chmod +x "$PYTHON_SCRIPT"
$PYTHON_CMD "$PYTHON_SCRIPT"

echo -e "
--- Script finished ---"

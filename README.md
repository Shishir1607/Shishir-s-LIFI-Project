# Li-Fi text link with two ESP32 boards

One ESP32 sends a short text string by switching an LED on and off. A second ESP32 reads a light sensor, rebuilds each character and prints it to the serial monitor.

## Hardware

- 2 ESP32 development boards
- 1 LED with a series resistor (transmitter)
- 1 photodiode or other light sensor with a bias resistor (receiver)
- Breadboard and jumper wires

| Board | Connection | Pin |
|---|---|---|
| Transmitter | LED | GPIO 5 |
| Receiver | Sensor output (analog) | GPIO 34 |

The receiver expects the reading to go **up** when light falls on the sensor.

## Running it

1. Install the Arduino IDE and the ESP32 board support. No extra libraries are needed.
2. Upload `Transmitter/Transmitter.ino` to one board and `Receiver/Receiver.ino` to the other.
3. Point the LED at the sensor.
4. Open the receiver's serial monitor at 9600 baud.

The transmitter sends `" The Boys"`, waits about a second and sends it again. To send something else, change `text` in `Transmitter.ino`.

## Protocol

The LED stays on when idle. Each character is sent as:

| Part | LED | Duration |
|---|---|---|
| Start bit | off | 20 ms |
| 8 data bits, least significant first | on = 1, off = 0 | 20 ms each |
| Stop bit | on | 20 ms |

There is a further 100 ms gap between characters, so the link carries about 3 characters per second.

## Calibration and limitations

- `THRESHOLD` in `Receiver.ino` (default 2500, on a 0 to 4095 scale) depends on your sensor and room light. Adjust it if you see nothing or random characters.
- `SAMPLING_TIME` must be the same in both sketches.
- The receiver waits one bit time after seeing the start bit, so it samples close to the edges of the data bits rather than their middle. Waiting one and a half bit times would likely be more reliable.
- There is no error checking. A missing light signal reads as a start bit, so the receiver prints junk when the LED is out of view.

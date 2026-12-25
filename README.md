# Li-Fi text link: Morse code over light

Type a message on one computer and it crosses to another board as flashes of light, with no radio and no wires between them. One ESP32 turns the text into Morse code and blinks an LED. A second ESP32 watches a light sensor, times each flash, decodes the Morse and shows the text on a small OLED screen.

![Browser demo of one ESP32 flashing Morse code at another](images/demo.webp)

*Browser demo, using the same timing as this code.* **[Try it](https://shishir1607.github.io/#projects/lifi)**

## How it works

1. You type a message into the serial monitor of the transmitter.
2. The text is converted to Morse code by a lookup function, `charToMorse()`, covering A to Z and 0 to 9.
3. The LED flashes the code. A short flash is a dot, a long one is a dash.
4. The receiver compares the sensor reading with a threshold and measures how long the light stays on or off.
5. `decodeMorse()` turns the dots and dashes back into text for the OLED and the serial monitor.

## Timing

| Part | Transmitter | How the receiver reads it |
|---|---|---|
| Dot | on for 200 ms | on for less than 400 ms |
| Dash | on for 600 ms | on for 400 ms or more |
| Gap inside a letter | off for 200 ms | ignored |
| Gap between letters | off for 800 ms in total | off for 500 ms or more |
| Gap between words | off for 2000 ms in total | off for 1000 ms or more |
| End of message | off | off for more than 2500 ms |

## Hardware

- 2 ESP32 development boards
- 1 LED with a series resistor
- 1 light-dependent resistor (LDR) with a fixed resistor, as a voltage divider
- 1 SSD1306 OLED, 128 x 64, I2C address `0x3C`

| Board | Part | Pin |
|---|---|---|
| Transmitter | LED | GPIO 12 |
| Receiver | LDR divider output | GPIO 2 |
| Receiver | OLED SDA | GPIO 21 |
| Receiver | OLED SCL | GPIO 22 |

The sensor reading must go **up** when light falls on the LDR.

## Running it

1. In the Arduino IDE, install ESP32 board support and the `Adafruit GFX` and `Adafruit SSD1306` libraries.
2. Upload `Transmitter/Transmitter.ino` to one board and `Receiver/Receiver.ino` to the other.
3. Point the LED at the LDR.
4. Open the transmitter's serial monitor at 115200 baud, with the line ending set to **New Line**.
5. Type a message such as `hello world` and press Enter. It appears on the receiver's OLED about 2.5 seconds after the last flash.

## Limitations

- `threshold` in `Receiver.ino` (350) depends on the sensor and the room light, so it may need adjusting.
- Only letters, numbers and spaces are sent. Other characters are skipped.
- There is no error checking. A blocked or stray flash changes the decoded letter.

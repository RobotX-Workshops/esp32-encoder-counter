# ESP32 Single-Channel Encoder Counter

A simple and efficient Arduino sketch for reading a single channel of a rotary or linear encoder using an ESP32 microcontroller. This project uses hardware interrupts for accurate, non-blocking pulse counting.

## Features

- **ESP32 Optimized:** Uses the `IRAM_ATTR` for fast and reliable interrupt handling.
- **Object-Oriented:** Encapsulated in a `SinglePinEncoder` class for clean and reusable code.
- **Non-Blocking:** Accurately counts encoder pulses in the background without interrupting the main loop's timing.
- **Simple to Use:** Includes a straightforward example demonstrating how to read and reset the count.

## Hardware Required

- An ESP32 Development Board (e.g., DOIT DEVKIT V1, NodeMCU-32S,Seeed Studio XIAO ESP32C3)
- A single-channel mechanical or optical encoder
- Jumper Wires
- A micro-USB cable

## Wiring Instructions

Connect the encoder to your ESP32 board as follows. Note that most encoders require power.

| Encoder Pin   | ESP32 Pin |
| :----------   | :---------- |
| **VCC / +**   | `3V3`       |
| **GND**       | `GND`       |
| **Channel A** | `GPIO 23/3` |

*If you use a different pin, remember to update the `ENCODER_PIN` constant in the `.ino` file.*

## Setup and Installation Guide

### Part 1: Configure the Arduino IDE

Before you can upload the sketch, you need to teach the Arduino IDE how to work with ESP32 boards.

1.  **Open Preferences:** Start the Arduino IDE. Go to `File > Preferences` (or `Arduino IDE > Settings...` on macOS).

2.  **Add Board Manager URL:** Find the text box labeled "Additional Boards Manager URLs". Paste the following URL into the box:
    ```
    [https://dl.espressif.com/dl/package_esp32_index.json](https://dl.espressif.com/dl/package_esp32_index.json)
    ```
    If there are other URLs in the box, add this one on a new line. Click "OK".

3.  **Install ESP32 Boards:** Go to `Tools > Board > Boards Manager...`. In the search bar, type `esp32`. The "esp32 by Espressif Systems" package will appear. Click the "Install" button. This download may take a few minutes.

### Part 2: Upload the Sketch

1.  **Connect Hardware:** Wire your encoder to the ESP32 as shown in the "Wiring Instructions" section above. Connect the ESP32 to your computer with the USB cable.

2.  **Select Board:** In the Arduino IDE, go to `Tools > Board > ESP32 Arduino` and select **`ESP32S3 Dev Module`**.

3.  **Configure Board Settings:** With the board selected, go back to the `Tools` menu and ensure the following settings are active. **This is the most critical step for serial communication to work on ESP32-S3 boards.**
    * **USB Mode:** `USB-OTG (TinyUSB)`
    * **USB CDC on Boot:** `Enabled`

4.  **Select Port:** Go to `Tools > Port` and select the serial port for your device (e.g., `/dev/ttyACM0` or `COM3`).

5.  **Upload:** Open the `esp32_single_encoder.ino` file. Click the "Upload" button (the right-pointing arrow).

6.  **Monitor Output:** Once the upload is complete, open the Serial Monitor (`Tools > Serial Monitor`) and set the baud rate in the bottom-right corner to **115200**. You should now see the output. You may need to press the "RST" button on the board after opening the monitor.

## License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.

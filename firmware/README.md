# ESP32 firmware for the dual-sensor patch

[Open the demonstration sketch](BDD_Extravasation_Demo/BDD_Extravasation_Demo.ino)

This Arduino sketch follows Listing 1 in Section 3.4 of the BM 2210 Group 1 project report (printed pages 8–11). The team used this code for its demonstration. The source was recovered from the PDF, with the line wrapping and spacing restored. The line numbers match the listing.

> **Bench demonstration only.** The OLED message “Patient is Critical” is the original prototype alert. It indicates that a signal crossed a programmed threshold. It cannot establish a patient's condition.

## What the sketch does

1. **Calibration.** The ESP32 samples two ADS1115 voltage channels and one MLX90614 temperature reading at 500 ms intervals. It averages the readings over the first 60 seconds.
2. **Monitoring.** The program compares each reading with its own baseline. A change in either direction greater than 0.1 V on either voltage channel **or** greater than 0.5 °C on the temperature channel triggers the alert.
3. **Alert.** GPIO 12 goes high, the OLED shows the alert and polling stops. The alert stays active until the controller resets.

The code uses any one of the three deviations as its trigger (lines 136–138). Section 5.4 describes a simultaneous impedance drop and temperature shift. This sketch uses the voltage readings directly and does not calculate a percentage change in impedance.

## Verify in Arduino IDE

1. Install the [ESP32 board package by Espressif Systems](https://docs.espressif.com/projects/arduino-esp32/en/latest/installing.html) and select the board matching your ESP32.
2. Use [Library Manager](https://support.arduino.cc/hc/en-us/articles/5145457742236-Install-libraries-in-the-Arduino-IDE) to install the Adafruit libraries below. Accept the dependencies, including Adafruit BusIO.
3. Open `BDD_Extravasation_Demo/BDD_Extravasation_Demo.ino`. Keep the sketch and its enclosing folder named alike.
4. Click **Verify** (✓) to compile without uploading to a board.

| Library | Purpose |
| --- | --- |
| [Adafruit ADS1X15](https://github.com/adafruit/Adafruit_ADS1X15) | ADS1115 analog-to-digital converter |
| [Adafruit MLX90614 Library](https://github.com/adafruit/Adafruit-MLX90614-Library) | Infrared temperature reading |
| [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library) | Display graphics and text |
| [Adafruit SSD1306](https://github.com/adafruit/Adafruit_SSD1306) | 128 × 64 OLED display |

The ESP32 board package supplies `Wire.h` and `driver/ledc.h`. The report does not specify exact board package or library versions.

## Hardware settings in Listing 1

| Function | Configuration |
| --- | --- |
| I²C | SDA on GPIO 21 and SCL on GPIO 22 |
| ADS1115 | Address `0x48`, inputs A0 and A1, gain `GAIN_ONE` |
| OLED | Address `0x3C`, 128 × 64 pixels |
| Demodulation clocks | 50 kHz, 8-bit resolution and 50% duty cycle. GPIO 4 and 23 share the same phase. GPIO 18 is offset by a quarter cycle. |
| Buzzer | GPIO 12 starts low and goes high on alert. |
| LED | GPIO 13 is set high at startup and again on alert. The code never changes its level after startup. |

## Verification and limits

The reconstructed source passed ten desktop C++ tests with simulated sensor inputs. These covered stable readings, deviations within the limits, the exact temperature threshold, positive and negative changes on each channel, and a combined event. The tests also checked calibration and alert persistence. The reconstructed sketch also compiled for ESP32 in Arduino IDE. A repeat test of this copy on the physical prototype is still pending.

The original sketch does not check sensor initialization results or handle invalid readings. The demonstration thresholds have no established clinical interpretation.

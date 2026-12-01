# Hardware Test & Calibration Sketches

This directory contains standalone Arduino sketches used to test and calibrate individual hardware modules on the ESP32 before integrating them into the main `ENERGY_MANAGER.ino` firmware.

> **Note**: In the Arduino IDE, open each `.ino` file individually (or place it inside a folder matching its filename) to compile and upload. Serial Monitor baud rate for all sketches is **`115200`**.

| Sketch | Hardware Tested | Pin(s) | Purpose |
| :--- | :--- | :--- | :--- |
| [`test1.ino`](test1.ino) | ACS712 & ZMPT101B | GPIO 34, GPIO 35 | **No-load ADC baseline test** — samples 2,000 readings and prints average, min, and max 12-bit ADC values. |
| [`test2.ino`](test2.ino) | ACS712 & ZMPT101B | GPIO 34, GPIO 35 | **RMS noise floor test** — calculates DC midpoint offset and RMS AC variation around the midpoint with no mains connected. |
| [`test3.ino`](test3.ino) | ACS712 (5A) | GPIO 34 | **DC current measurement test** — converts ADC delta from the measured zero-current offset (`3026.0`) into current (A and mA) using `185 mV/A` sensitivity. |
| [`sketch_nov3a/sketch_nov3a.ino`](sketch_nov3a/sketch_nov3a.ino) | Relay Module | GPIO 27 | **Relay switching test** — toggles GPIO 27 every 2 seconds to verify relay actuation and active-HIGH/LOW polarity. |

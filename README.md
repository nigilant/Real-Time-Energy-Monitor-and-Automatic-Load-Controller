# Real-Time Energy Monitor and Automatic Load Controller

![Platform](https://img.shields.io/badge/Platform-ESP32-blue?logo=espressif)
![Framework](https://img.shields.io/badge/Framework-Arduino%20IDE-00979D?logo=arduino)
![IoT](https://img.shields.io/badge/IoT-Blynk%202.0-23C48E)

An **ESP32-based real-time energy monitoring and automatic load control system** driven by a **Finite State Machine (FSM)**. It monitors voltage, current, power, and cumulative energy consumption, displays live metrics locally on a 16×2 I2C LCD, streams telemetry to a **Blynk IoT** dashboard, and automatically disconnects the load via a relay during critical overload conditions.

> **Academic Project** — *BACSE103: Computation Structures*, School of Computer Science and Engineering, **VIT Chennai** (Fall Semester 2026–27).

---

## Features

- **Real-Time Telemetry**: Tracks Voltage (V), Current (A / mA), Power (W), and cumulative Energy (kWh) at 1-second intervals.
- **5-State Finite State Machine (FSM)**: Deterministic transitions across `NORMAL`, `WARNING`, `OVERLOAD`, `CUT_OFF`, and `RECOVERY` with hysteresis (`RECOVERY_POWER`) to prevent rapid relay chattering.
- **Automatic Relay Protection**: Active-LOW relay control disconnects the load automatically in the `CUT_OFF` state and restores power once demand drops to a safe level.
- **Dual Monitoring Interfaces**:
  - **Local**: 16×2 I2C LCD showing live power, current, and current FSM state, plus detailed 115200-baud Serial Monitor logs.
  - **Remote**: Blynk IoT mobile/web dashboard over Wi-Fi.
- **Safe Demo Mode**: Built-in simulated power profile (`DEMO_MODE`) cycles through all 5 FSM states every 10 seconds so the full control logic can be verified safely without live AC mains.
- **Hardware Calibration & Test Suite**: Dedicated diagnostic sketches for ACS712 baseline/RMS/DC testing, ZMPT101B baseline/RMS testing, and relay verification.

---

## System Architecture

```mermaid
flowchart LR
    V["ZMPT101B<br/>Voltage Sensor"] --> ESP["ESP32<br/>ADC + Power Calc<br/>+ FSM Controller"]
    C["ACS712<br/>Current Sensor"] --> ESP
    ESP -->|I2C GPIO 21/22| LCD["16x2 I2C LCD<br/>Local Display"]
    ESP -->|Wi-Fi| BLYNK["Blynk IoT<br/>Remote Dashboard"]
    ESP -->|GPIO 27 Active-LOW| RELAY["Relay Module<br/>Load Control"]
```

---

## Finite State Machine (FSM)

### State Diagram

```mermaid
stateDiagram-v2
    [*] --> NORMAL
    NORMAL --> WARNING : P >= 80 W
    NORMAL --> OVERLOAD : P >= 100 W
    NORMAL --> CUT_OFF : P >= 120 W

    WARNING --> NORMAL : P < 80 W
    WARNING --> OVERLOAD : P >= 100 W
    WARNING --> CUT_OFF : P >= 120 W

    OVERLOAD --> CUT_OFF : P >= 120 W
    OVERLOAD --> RECOVERY : P < 80 W

    CUT_OFF --> RECOVERY : P <= 70 W

    RECOVERY --> NORMAL : P <= 70 W
    RECOVERY --> WARNING : P >= 80 W
    RECOVERY --> OVERLOAD : P >= 100 W
    RECOVERY --> CUT_OFF : P >= 120 W
```

### State & Threshold Summary (Demo Configuration)

| State | Power Condition | Relay / Load | Purpose |
| :--- | :--- | :--- | :--- |
| **`NORMAL`** | `< 80 W` | **ON** (`LOW`) | Safe operating range |
| **`WARNING`** | `80 W – 99.9 W` | **ON** (`LOW`) | Elevated power demand alert |
| **`OVERLOAD`** | `100 W – 119.9 W` | **ON** (`LOW`) | High-load condition detected |
| **`CUT_OFF`** | `>= 120 W` | **OFF** (`HIGH`) | Protective load disconnection |
| **`RECOVERY`** | `<= 70 W` | **ON** (`LOW`) | Safe recovery transition back to `NORMAL` |

> **Demo Cycle (`DEMO_MODE = true`)**: At `230 V`, simulated power steps every 10 seconds through `50 W` (`NORMAL`) → `90 W` (`WARNING`) → `110 W` (`OVERLOAD`) → `130 W` (`CUT OFF`) → `50 W` (`RECOVERY`).

---

## Hardware & Pinout

### Bill of Materials

| Component | Qty | Role |
| :--- | :---: | :--- |
| ESP32 Dev Module | 1 | Main microcontroller, ADC, Wi-Fi, FSM execution |
| ACS712 Current Sensor (5A) | 1 | Analog current measurement (~185 mV/A) |
| ZMPT101B Voltage Sensor | 1 | Analog AC voltage sensing module |
| 16×2 I2C LCD (`0x27`) | 1 | Local display for power, current, and FSM state |
| 1-Channel Relay Module | 1 | Active-LOW load switching (`LOW` = ON, `HIGH` = OFF) |
| Breadboard, Jumper Wires & USB Cable | — | Low-voltage prototyping and flashing |

### ESP32 Wiring Table

| Peripheral | Signal / Pin | ESP32 GPIO | Notes |
| :--- | :--- | :--- | :--- |
| **ACS712** | `OUT` | `GPIO 34` | Input-only 12-bit ADC channel |
| **ZMPT101B** | `OUT` | `GPIO 35` | Input-only 12-bit ADC channel |
| **16×2 I2C LCD** | `SDA` / `SCL` | `GPIO 21` / `GPIO 22` | Default I2C address `0x27` |
| **Relay Module** | `IN1` | `GPIO 27` | Active-LOW (`LOW` = ON, `HIGH` = OFF) |

---

## Blynk IoT Configuration

Create a template in the [Blynk Console](https://blynk.cloud/) with the following **Datastreams (Virtual Pins)**:

| Virtual Pin | Name | Data Type | Units | Description |
| :---: | :--- | :--- | :--- | :--- |
| **`V0`** | Voltage | Double | V | Supply / simulated voltage |
| **`V1`** | Current | Double | mA | Load current in milliamps (`current * 1000`) |
| **`V2`** | Power | Double | W | Instantaneous power |
| **`V3`** | Energy | Double | kWh | Cumulative energy consumption |
| **`V4`** | FSM State | String | — | Current state (`NORMAL`, `WARNING`, `OVERLOAD`, `CUT OFF`, `RECOVERY`) |

---

## Getting Started

### 1. Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software) (2.x recommended)
- **ESP32 Board Package** by Espressif Systems (via *Boards Manager*)
- Required Arduino Libraries (via *Library Manager*):
  - **Blynk** by Volodymyr Shymanskyy (`BlynkSimpleEsp32.h`)
  - **LiquidCrystal I2C** by Frank de Brabander (`LiquidCrystal_I2C.h`)
  - Built-in ESP32 libraries: `WiFi.h`, `Wire.h`

### 2. Configure Credentials

Credentials are kept out of version control using `secrets.h`.

1. Copy `ENERGY_MANAGER/secrets.h.example` to `ENERGY_MANAGER/secrets.h`.
2. Fill in your Blynk Template ID, Auth Token, and 2.4 GHz Wi-Fi credentials:

```cpp
#define BLYNK_TEMPLATE_ID   "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Energy Usage Monitor"
#define BLYNK_AUTH_TOKEN    "YOUR_BLYNK_AUTH_TOKEN"

#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"
```

### 3. Build & Upload

1. Open `ENERGY_MANAGER/ENERGY_MANAGER.ino` in Arduino IDE.
2. Select **Board**: `ESP32 Dev Module` and the corresponding **COM Port**.
3. Click **Upload**.
4. Open the **Serial Monitor** at **`115200` baud** to view live telemetry, FSM transitions, and relay status.

---

## Repository Structure

```text
.
├── ENERGY_MANAGER/
│   ├── ENERGY_MANAGER.ino          # Main ESP32 sketch (FSM + LCD + Relay + Blynk)
│   ├── secrets.h.example           # Template for Blynk & Wi-Fi credentials
│   ├── Real Time Energy Monitor Project Report - Formatted.docx
│   └── test/                       # Standalone sensor & relay calibration sketches
│       ├── README.md               # Guide to each hardware test sketch
│       ├── test1.ino               # ACS712 & ZMPT101B no-load ADC baseline test
│       ├── test2.ino               # AC sensor midpoint & RMS noise floor test
│       ├── test3.ino               # ACS712 DC current calibration test
│       └── sketch_nov3a/
│           └── sketch_nov3a.ino    # Relay module GPIO 27 toggle test
├── Energy_Monitor_FSM.pptx         # Project presentation deck
├── .gitignore
├── .gitattributes
└── README.md
```

---

## Safety Disclaimer & Limitations

> **WARNING**: Mains AC voltage (110 V–240 V) is hazardous and can cause severe injury or equipment damage.

- The current release operates in **`DEMO_MODE`** using simulated voltage and power profiles so the FSM logic, LCD display, relay control signal, and Blynk dashboard can be demonstrated safely in a classroom/lab environment without connecting live AC appliances.
- Direct AC mains integration requires proper electrical isolation, fusing, enclosure protection, and calibrated RMS sensor conditioning before real-world deployment.

---

## Future Enhancements

- Replace simulated readings with calibrated real-time AC RMS voltage and current sensing.
- Implement synchronized voltage–current sampling for true power and power factor measurement.
- Add persistent energy logging (SPIFFS/LittleFS/SD card) and historical analytics.
- Make FSM power thresholds configurable directly from the Blynk dashboard.
- Add sensor fault detection and hardware safety interlocks for mains-connected testing.

---

## Team & Contributions

| Member | Role / Contributions |
| :--- | :--- |
| **Rohit Anish P** | Software integration, FSM controller, and Blynk IoT setup |
| **Nigilan T** | Hardware connections, sensor integration, and testing |
| **Hariprithwin V S** | Component sourcing, circuit planning, and project documentation |
#   R e a l - T i m e - E n e r g y - M o n i t o r - a n d - A u t o m a t i c - L o a d - C o n t r o l l e r  
 
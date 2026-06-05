# Gas-and-flame-detection-system

## Overview

A low-cost, real-time safety system built on an **Arduino Uno** that detects gas leaks, open flames, and dangerous temperature levels. When a hazard is detected, it triggers a buzzer alarm and LED indicators for immediate visual + audio warning.

---

## Components

| Component | Model | Purpose |
|-----------|-------|---------|
| Microcontroller | Arduino Uno | Central processing unit |
| Gas Sensor | MQ-2 | Detects LPG, methane, CO |
| Flame Sensor | IR Sensor | Detects infrared from fire |
| Temperature Sensor | DHT11 | Monitors ambient temperature & humidity |
| Buzzer | — | Audio alert |
| Red LED | — | Visual alert for gas/flame |
| Yellow LED | — | Visual alert for high temperature |
| Breadboard + Jumper Wires | — | Circuit assembly |

---

## Pin Connections

| Component | Arduino Pin |
|-----------|-------------|
| MQ-2 Gas Sensor (analog out) | A0 |
| IR Flame Sensor (digital out) | D2 |
| DHT11 (data) | D3 |
| Buzzer | D8 |
| Red LED (gas/flame alert) | D9 |
| Yellow LED (temp alert) | D10 |

---

## How It Works

1. The Arduino reads the MQ-2 analog value every second.
2. It checks the IR sensor pin — LOW means a flame is present.
3. It reads temperature and humidity from the DHT11.
4. If any reading exceeds its threshold, the corresponding LED lights up and the buzzer sounds.
5. All readings are printed to the Serial Monitor (9600 baud) for real-time monitoring.

**Default thresholds** (adjustable at the top of the `.ino` file):
- Gas: MQ-2 analog value > `400` (~200 ppm LPG)
- Flame: IR sensor goes LOW
- Temperature: DHT11 reading > `50 °C`

---

## Setup & Upload

### Prerequisites
- [Arduino IDE](https://www.arduino.cc/en/software)
- DHT sensor library — install via Arduino IDE:
  `Sketch → Include Library → Manage Libraries → search "DHT sensor library" by Adafruit`

### Steps
1. Wire up components as per the pin table above.
2. Open `gas_flame_detection.ino` in Arduino IDE.
3. Select **Board:** Arduino Uno and the correct **Port**.
4. Click **Upload**.
5. Open **Serial Monitor** at 9600 baud to see live readings.

---

## Serial Monitor Output (Example)

```
=== Gas & Flame Detection System Initialised ===
─── Sensor Readings ───────────────────────────
Gas Level (MQ-2 analog) : 312
Flame Detected (IR)     : No
Temperature (DHT11)     : 28.00 °C
Humidity (DHT11)        : 55.00 %
✔  All readings normal.
─── Sensor Readings ───────────────────────────
Gas Level (MQ-2 analog) : 731
Flame Detected (IR)     : YES ⚠
Temperature (DHT11)     : 29.00 °C
⚠  ALERT: Gas/Flame hazard detected!
```

---

## Applications

- Home gas leak detection (LPG, CNG)
- Industrial fire safety
- Laboratory chemical gas monitoring
- Vehicles using LPG/CNG fuel

---

## Future Enhancements

- SMS/email alerts via GSM module or ESP8266 (IoT)
- LCD display for on-device readings
- Data logging to SD card or cloud

---

## License

Academic project — PES University, 2025.

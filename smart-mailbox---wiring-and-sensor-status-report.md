# Team 5 – Smart Mailbox (IoT Project)

## Hardware Wiring & Sensor Data Reading — Status Report

**Date:** December 31, 2026\
**Responsible:** Wiring & Sensor Data Reading\
**Development Environment:** macOS, VS Code + PlatformIO (Arduino Framework)\
**Target Board:** Heltec WiFi LoRa 32 V3 (ESP32-S3, `heltec_wifi_lora_32_V3`)

---

## 1. Component Inventory (BOM)

| Component | Part / Model | Interface / Type | Role in Smart Mailbox |
| :--- | :--- | :--- | :--- |
| Microcontroller | Heltec WiFi LoRa 32 V3 (ESP32-S3 + SX1262 LoRa + 0.96" OLED) | USB-C (CP2102 UART bridge) | Main controller, local status display, and wireless node |
| Door / Flap Sensor | PIC MS-332-3 (Normally Open flat reed sensor) | Digital Input (`INPUT_PULLUP`) | Detects when mailbox flap or door is opened/closed |
| Trigger Magnet | M04 housing magnet | Magnetic pair for MS-332-3 | Triggers reed switch state change |
| Environmental Sensor | AHT20 + BMP280 combo module | I²C (`0x38` / `0x76` or `0x77`) | Measures temperature, humidity, and barometric pressure |
| Distance Sensor | VL53L0/1XV2 Time-of-Flight (ToF) laser sensor | I²C (`0x29`) | Measures internal fill level / mail presence |
| Switching Transistor | BS170 N-channel MOSFET (TO-92) | Power/Signal Switching | Planned for power gating / switching |
| Connector Cable | Molex 151340202 (2-pin PicoBlade jumper) | Cable Assembly | Modular internal wiring harness |

---

## 2. Pin Allocation & Wiring Table

The Heltec V3 reserves `GPIO 17`, `18`, `21`, and `36` for its built-in OLED display. To avoid bus conflicts, all external I²C sensors are routed to a dedicated secondary I²C bus (`Wire1`).

| Device / Function | Sensor Pin | Heltec V3 Pin | Notes |
| :--- | :--- | :--- | :--- |
| **Built-in OLED (Internal)** | SDA / SCL / RST / VEXT | `GPIO 17` / `18` / `21` / `36` | `VEXT` (`GPIO 36`) set `LOW` to power display |
| **PIC MS-332-3 Reed Sensor** | Wire 1 / Wire 2 | `GPIO 4` / `GND` | Polarity-independent; `INPUT_PULLUP` enabled |
| **AHT20 + BMP280** | `VCC` / `GND` / `SDA` / `SCL` | `3V3` / `GND` / `GPIO 41` / `GPIO 42` | Shared external I²C bus (`Wire1`) |
| **VL53L0/1XV2 (ToF)** | `VIN` / `GND` / `SDA` / `SCL` | `3V3` / `GND` / `GPIO 41` / `GPIO 42` | Shared external I²C bus (`Wire1`) |

*Breadboard Power Note:* A single `GND` pin and `3V3` pin from the Heltec V3 are routed to the breadboard power rails (`–` and `+`) so all three sensors share common ground and power cleanly.

---

## 3. Completed Unit Tests & Verification

* \[x\] **Board & Toolchain Verification:** Configured PlatformIO (`heltec_wifi_lora_32_V3`, Arduino framework, CP2102 macOS driver). Confirmed firmware upload and onboard LED blink (`GPIO 35`) + Serial Monitor output (`115200` baud).
* \[x\] **Built-in OLED Display Test:** Integrated the `U8g2` library (`olikraus/U8g2`), enabled `VEXT` power (`GPIO 36`), and verified live status rendering on the 0.96" SSD1306 display.
* \[x\] **Reed Sensor (`MS-332-3`) + `M04` Magnet Test:** Wired to `GPIO 4` and `GND` with `INPUT_PULLUP`. Confirmed real-time switching between `OPEN` (`HIGH`/`1`) and `CLOSED` (`LOW`/`0`) on both the OLED screen and onboard LED.
* \[x\] **Combined Sensor Test Firmware:** Implemented a unified test script that continuously monitors `GPIO 4` while scanning the external I²C bus (`GPIO 41` / `42`) every 2 seconds and reporting results live on the OLED.

---

## 4. Current Issue & Next Steps

### Known Issue

* **Intermittent I²C Detection (`Found: 0 device(s)` / flickering readings):** The header pins on the `AHT20+BMP280` and `VL53L0/1XV2` breakout boards are currently loose / un-soldered, causing contact dropouts when the breadboard moves.

### Immediate Next Steps

1. **Hardware Fix:** Solder the 4-pin headers onto both the `AHT20+BMP280` and `VL53L0/1XV2` modules to guarantee solid electrical contact.
2. **Verify All I²C Addresses:** Re-run the combined scanner and confirm steady detection of `0x29` (VL53L0/1XV2), `0x38` (AHT20), and `0x76`/`0x77` (BMP280).
3. **Full Sensor Integration:** Replace the scanner stub with live sensor readout libraries to capture distance (mm), temperature (°C), humidity (%), pressure (hPa), and flap state (`OPEN`/`CLOSED`).
4. **Data Formatting:** Package combined readings into a structured format (e.g., JSON) ready for LoRa / Wi-Fi transmission.
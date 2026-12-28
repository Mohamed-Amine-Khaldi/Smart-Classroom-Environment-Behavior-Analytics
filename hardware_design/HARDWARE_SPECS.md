# 🔧 Hardware Engineering & Power Budget Analysis

This directory contains the complete electrical schematic, PCB layout sources, and manufacturing artifacts (`Gerber`, `BOM`, `PickAndPlace`) for the **Smart Classroom Edge Telemetry Node**.

---

## 📊 Component Technical Specifications

| Component | Model / Chip | Key Measurement Specifications | Interface | Operating Voltage |
| :--- | :--- | :--- | :--- | :--- |
| **Microcontroller** | ESP32-S3-N16R8 | Dual-core Xtensa LX7 (240 MHz), 16MB Flash, 8MB Octal PSRAM, 2.4 GHz Wi-Fi | UART / GPIO | 5V USB / 3.3V Logic |
| **Temp & Humidity** | AHT20 | Range: `-40°C to +85°C` (±0.3°C accuracy) \| `0–100% RH` (±2% accuracy) | I2C (`0x38`) | 3.3V |
| **Barometric Pressure** | BMP280 | Range: `300–1100 hPa` (±0.12 hPa relative accuracy) | I2C (`0x76`) | 3.3V |
| **Ambient Light** | GY-30 (BH1750FVI) | 16-bit digital illuminance sensor, Range: `1 – 65,535 Lux` | I2C (`0x23`) | 3.3V |
| **Acoustic Microphone** | INMP441 MEMS | Omnidirectional, 24-bit digital output, `61 dBA SNR`, `60 Hz – 15 kHz` | I2S Bus | 3.3V |
| **Local Display** | SSD1306 OLED | `0.96-inch`, `128 × 64` monochrome pixels | I2C (`0x3C`) | 3.3V |

---

## 🔋 Power Budget & Portable Runtime Estimation

The system is powered externally via a standard **5V USB Power Bank** stepped down to **3.3V** by the onboard AMS1117 linear voltage regulator.

### Estimated Current Draw (Continuous Wi-Fi Telemetry Mode)
* **ESP32-S3 (Active Wi-Fi TX/RX average):** `~150 mA`
* **SSD1306 OLED Display (Active text rendering):** `~20 mA`
* **CH340C UART Bridge & Onboard Regulator Quiescent:** `~17 mA`
* **Status LED (Single active LED via 220Ω at 3.3V):** `~6 mA`
* **Environmental Sensors Combined (AHT20 + BMP280 + BH1750 + INMP441):** `~4 mA`
* **Total Estimated System Draw:** **`~197 mA` (~0.20 A at 5V)**

### Portable Autonomy Calculation
Standard USB Power Banks rate capacity at the internal `3.7V` Li-ion cell voltage. Accounting for DC-DC boost conversion to `5V` (`~85%` efficiency):
* **Usable 5V Capacity (5,000 mAh Power Bank):** `5000 × (3.7 / 5.0) × 0.85 ≈ 3,145 mAh`
* **Estimated Continuous Runtime (5,000 mAh):** `3,145 mAh / 197 mA ≈ 15.9 hours`
* **Estimated Continuous Runtime (10,000 mAh):** **`~31.8 hours`**

---

## 🧱 Mechanical & Thermal Design Notes

1. **Custom PCB Footprint (95mm × 80mm):** Designed to stay under the standard `100mm × 100mm` manufacturing threshold.
2. **Thermal Isolation:** The AHT20+BMP280 sensor is positioned in the bottom-right corner, physically isolated from the ESP32-S3 RF shield and AMS1117 regulator to prevent self-heating bias in temperature readings.
3. **Modular Sockets:** Through-hole 2.54mm female pin headers allow non-destructive installation and replacement of the microcontroller and all sensor modules.
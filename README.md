# 🎓 Smart Classroom: Environment & Behavior Analytics

<div align="center">

![Project Status](https://img.shields.io/badge/Status-Active%20Development-orange?style=for-the-badge)
![Focus](https://img.shields.io/badge/Domain-Data%20Analytics%20%26%20Telemetry-blue?style=for-the-badge)
![Hardware](https://img.shields.io/badge/Hardware-ESP32--S3--N16R8-red?style=for-the-badge)
![Academic](https://img.shields.io/badge/Academic-BSc%20Graduation%20Project-green?style=for-the-badge)

<p align="center">
  <b>An end-to-end Data Analytics platform combining real-time environmental telemetry 🌡️ and Computer Vision 👁️ to analyze classroom conditions, student engagement, and behavioral patterns for learning space optimization.</b>
</p>

</div>

---

## 📌 Project Overview

This project is a **Bachelor's Graduation Project in Computer Science and Technology**. Its core mission is to treat the physical classroom as a live data source—collecting environmental telemetry, student comfort feedback, and behavioral observations to uncover actionable insights for academic space optimization.

The system operates as a cohesive **Data Analytics architecture**:
- **Data Acquisition:** Real-time edge sensor telemetry (microclimate, lighting, acoustics) combined with computer vision behavioral observations.
- **Data Engineering & Storage:** Python backend pipeline structuring and persisting historical time-series and occupancy metrics in PostgreSQL.
- **Analytics & Visualization:** Interactive dashboards displaying descriptive statistics, diagnostic correlations, student feedback alignment, and optimization insights.

---

## 🚀 Current Progress (24 December 2026)

> **Latest Update:** Physical hardware prototyping on breadboard has been verified with live sensor data (`19.2°C` ambient reading on SSD1306 OLED). To eliminate fragile jumper wires and ensure product-grade reliability for classroom deployment and defense, the circuit has now transitioned to a **Custom PCB Design** in EasyEDA (`hardware_design/`), integrating the BH1750 ambient light sensor and Wi-Fi configuration push button.

---

## 🔌 Hardware Pinout & Architecture

| Component | Purpose | Pin Mapping (ESP32-S3) | Protocol / Bus |
| :--- | :--- | :--- | :--- |
| **SSD1306 OLED (0.96")** | Live local telemetry display | `SDA`: **GPIO 4** \| `SCL`: **GPIO 5** | I2C (`0x3C`) |
| **AHT20 + BMP280** | Temperature, Humidity & Pressure | `SDA`: **GPIO 4** \| `SCL`: **GPIO 5** | I2C (`0x38` / `0x76`) |
| **GY-30 (BH1750)** | Ambient light intensity (Lux) | `SDA`: **GPIO 4** \| `SCL`: **GPIO 5** | I2C (`0x23`) |
| **INMP441 Microphone** | Classroom acoustic noise level | `SCK`: **GPIO 15** \| `WS`: **GPIO 16** \| `SD`: **GPIO 17** | I2S Digital Audio |
| **Status Indicators** | Green (Connected) / Red (Alert/Config) | `Green`: **GPIO 1** \| `Red`: **GPIO 2** | Digital Output (220Ω) |
| **Config Button** | Trigger Wi-Fi setup portal | `Button`: **GPIO 42** | Digital Input (`PULLUP`) |

---

## 📂 Repository Structure

    Smart-Classroom-Environment-Behavior-Analytics/
    ├── docs/                  # Prototype photography & schematic exports
    ├── esp32_code/            # C++ embedded code for ESP32-S3 sensor acquisition
    ├── hardware_design/       # EasyEDA source files (.json) & PCB production artifacts
    └── README.md              # Project documentation & progress log

---

## 📸 Hardware Evolution & Documentation

### 1. Initial Breadboard Verification (`v1.1`)
<div align="center">
  <img src="docs/prototype_v1.jpg" alt="Breadboard Prototype" width="550" />
  <p><i>Figure 1: Live breadboard verification displaying ambient AHT20 temperature (19.2°C) on the SSD1306 OLED.</i></p>
</div>

### 2. Custom PCB Schematic (`v1.2`)
<div align="center">
  <img src="docs/schematic.png" alt="EasyEDA Circuit Schematic" width="750" />
  <p><i>Figure 2: Full EasyEDA schematic unifying all sensors, OLED, LEDs, and push button to replace loose breadboard jumpers.</i></p>
</div>

---

## 📜 Version History

- **v1.0 (22 December 2026):** Initial hardware smoke test (ESP32-S3 + SSD1306 OLED + Status LEDs).
- **v1.1 (23 December 2026):** Verified real-time ambient telemetry (AHT20: 19.2°C) on physical breadboard.
- **v1.2 (24 December 2026):** Completed full EasyEDA circuit schematic (`docs/schematic.png` & `hardware_design/`) integrating BH1750 and push button to transition to a custom PCB.

---

## 👨‍💻 Author

- **Mohamed Amine Khaldi**  
  *BSc in Computer Science and Technology*  
  *Focus: Data Analytics & Intelligent Systems*

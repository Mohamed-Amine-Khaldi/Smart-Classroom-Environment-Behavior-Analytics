# 🎓 Smart Classroom: Environment & Behavior Analytics

<div align="center">

![Project Status](https://img.shields.io/badge/Status-Phase%201%3A%20Hardware%20Prototyping-orange?style=for-the-badge)
![Focus](https://img.shields.io/badge/Domain-Data%20Analytics%20%26%20IoT-blue?style=for-the-badge)
![ESP32](https://img.shields.io/badge/Hardware-ESP32--S3--N16R8-red?style=for-the-badge)
![License](https://img.shields.io/badge/Academic-BSc%20Graduation%20Project-green?style=for-the-badge)

<p align="center">
  <b>An end-to-end Data Analytics platform combining real-time environmental telemetry 🌡️ and Computer Vision 👁️ to optimize classroom environments and analyze student engagement.</b>
</p>

</div>

---

## 📌 Project Overview

This project is a **Bachelor's Graduation Project in Computer Science and Technology**. The primary objective is to build an intelligent, data-driven system that monitors learning environments and student behavior to provide actionable analytics for academic institutions.

The platform integrates:
- **Environmental Telemetry:** Physical edge node monitoring microclimate variables (Temperature, Humidity, Pressure, Sound, and Light).
- **Behavioral Analytics (Upcoming):** Computer Vision pipeline to monitor classroom occupancy, attention levels, and device distractions.
- **Analytics Pipeline:** Real-time data streaming to a Python backend, SQL historical modeling, and business intelligence dashboards.

---

## 🚀 Current Milestone: Phase 1 — Hardware Validation & Smoke Test

> ⚠️ **Current Status (22 December 2026):** Phase 1 prototyping is complete! The core physical bus, display, and initial microclimate sensors have been physically wired, flashed, and verified on a solderless breadboard.

### 🧪 Current Working Hardware Setup:
- [x] **ESP32-S3-N16R8:** Main microcontroller operational via UART/CH340 (COM port).
- [x] **0.96" SSD1306 OLED Display:** Verified working over I2C bus (`0x3C`), displaying live metrics and custom header.
- [x] **AHT20 Sensor:** Verified working over I2C bus (`0x38`), streaming real-time ambient temperature and relative humidity.
- [x] **Status LED Array:** Operational on GPIO 1 (Green) and GPIO 2 (Red) with current-limiting resistors.
- [x] **INMP441 MEMS Microphone:** Physically connected via digital I2S bus (ready for sound-level analysis phase).

---

## 🔌 Hardware Pinout (Current Configuration)

| Component | Pin | ESP32-S3 GPIO | Bus / Protocol | Notes |
| :--- | :--- | :--- | :--- | :--- |
| **OLED SSD1306** | SDA / SCL | **GPIO 4 / GPIO 5** | I2C (Shared) | Display output (0x3C) |
| **AHT20 + BMP280** | SDA / SCL | **GPIO 4 / GPIO 5** | I2C (Shared) | Temp & Humidity (0x38) |
| **Green Status LED** | Anode (+) | **GPIO 1** | Digital Output | Via 220Ω Resistor |
| **Red Status LED** | Anode (+) | **GPIO 2** | Digital Output | Via 220Ω Resistor |
| **INMP441 Microphone** | SCK / WS / SD | **GPIO 15 / 16 / 17** | I2S Audio | Audio telemetry |
| **All Modules** | VCC / GND | **3.3V / GND** | Power Rails | Dedicated power distribution |

---

## 📸 Prototype Snapshot

<div align="center">
  <img src="docs/prototype_v1.jpg" alt="Phase 1 Breadboard Prototype" width="600" />
  <p><i>Figure 1: Phase 1 Breadboard Prototype displaying live AHT20 sensor data on the SSD1306 OLED.</i></p>
</div>

---

## 🗺️ Project Development Roadmap

- [x] **Phase 1: Hardware Smoke Testing** (ESP32-S3, OLED, AHT20, LEDs verified)
- [ ] **Phase 2: Ambient Lighting Module** (Integrating GY-30 BH1750 Lux sensor upon delivery)
- [ ] **Phase 3: Sound Level Processing** (Computing dBA noise telemetry with INMP441 via I2S)
- [ ] **Phase 4: Wi-Fi Provisioning & FastAPI Backend** (Wireless data ingestion)
- [ ] **Phase 5: PostgreSQL Database Architecture** (Time-series data storage & relational schema)
- [ ] **Phase 6: Computer Vision Module** (Classroom occupancy & behavioral analytics using OpenCV/YOLO)
- [ ] **Phase 7: Analytics Dashboard & Recommendations** (Interactive Streamlit platform with Plotly)

---
### 📜 Version History
- **v1.0 (22 Dec 2026):** Initial hardware smoke test (ESP32-S3 + OLED).
- **v1.1 (23 Dec 2026):** Verified physical AHT20 sensor data (19.2°C) and status indicators.

## 👨‍💻 Author

- **Mohamed Amine Khaldi**  
  *BSc in Computer Science and Technology*  
  *Focus: Data Analytics & Intelligent Systems*

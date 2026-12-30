# 🎓 Smart Classroom: Environment & Behavior Analytics

<div align="center">

![Project Status](https://img.shields.io/badge/Status-Active%20Hardware%20Design-orange?style=for-the-badge)
![Focus](https://img.shields.io/badge/Domain-Data%20Analytics%20%26%20Telemetry-blue?style=for-the-badge)
![Hardware](https://img.shields.io/badge/Hardware-ESP32--S3--N16R8-red?style=for-the-badge)
![Academic](https://img.shields.io/badge/Academic-BSc%20Graduation%20Project-green?style=for-the-badge)

<p align="center">
  <b>An end-to-end Data Analytics platform combining real-time environmental telemetry 🌡️ and Computer Vision 👁️ to analyze classroom conditions, student engagement, and behavioral patterns for learning space optimization.</b>
</p>

</div>

---

## 📌 Project Overview

This project is a **Bachelor's Graduation Project in Computer Science and Technology**. Its core mission is to treat the physical university classroom as an active data environment—acquiring microclimate telemetry, ambient lighting, acoustic noise levels, and computer vision student behavior to uncover actionable insights for academic space optimization.

The system is engineered as a robust **Data Analytics pipeline**:
- **Data Ingestion:** Real-time edge acquisition (microclimate, lighting, sound levels) and camera-based behavioral tracking.
- **Data Engineering:** High-throughput Python backend streaming and persisting structured time-series metrics into PostgreSQL.
- **Analytics & Intelligence:** Interactive business intelligence dashboards correlating environmental factors with student occupancy, attention, and anonymous feedback.

---

## 🔄 Engineering Evolution: Transition from Breadboard to Custom PCB

Following successful initial breadboard validation, the physical hardware underwent a critical engineering transition to a **Custom 2-Layer PCB Shield (95mm × 80mm)** designed in EasyEDA (`hardware_design/`).

### Why Transition to a Custom PCB?
1. **Field Reliability & Defense Portability:** Traditional solderless breadboards with 20+ flying DuPont wires are fragile. Transporting the system to the graduation defense or deploying it in a live classroom risks loose connections, electrical noise, and power drops. A printed circuit board permanently embeds connections in solid copper traces.
2. **Thermal & Noise Isolation:** Microcontrollers like the ESP32-S3 generate ambient heat during wireless transmission. On the custom PCB, the AHT20+BMP280 temperature sensor is intentionally isolated in the bottom-right quadrant, far away from the ESP32's power regulator, ensuring accurate temperature readings.
3. **Modular Plug-and-Play Architecture (Zero Component Soldering):** Instead of permanently soldering expensive sensors directly to the board, the PCB incorporates standard 2.54mm female header sockets. The ESP32-S3, SSD1306 OLED, AHT20+BMP280, BH1750, and INMP441 plug directly into sockets like modular blocks, protecting components while allowing instant maintenance.
4. **Integrated UI Controls:** The PCB routes onboard status LEDs (Green on GPIO 1, Red on GPIO 2 with 220Ω resistors) and a dedicated tactile push button (GPIO 42) for triggering local Wi-Fi configuration.

---

## 🔌 Hardware Pinout & Bus Architecture

| Component | Purpose | ESP32-S3 Pin Mapping | Protocol / Bus | Operating Voltage |
| :--- | :--- | :--- | :--- | :--- |
| **SSD1306 OLED (0.96")** | Local status & live telemetry display | `SDA`: **GPIO 4** \| `SCL`: **GPIO 5** | I2C Bus (`0x3C`) | 3.3V |
| **AHT20 + BMP280** | Temperature, Humidity & Atmospheric Pressure | `SDA`: **GPIO 4** \| `SCL`: **GPIO 5** | I2C Bus (`0x38` / `0x76`) | 3.3V |
| **GY-30 (BH1750)** | Ambient classroom illumination (Lux) | `SDA`: **GPIO 4** \| `SCL`: **GPIO 5** | I2C Bus (`0x23`) | 3.3V |
| **INMP441 MEMS Mic** | Classroom acoustic noise monitoring | `SCK`: **GPIO 15** \| `WS`: **GPIO 16** \| `SD`: **GPIO 17** | I2S Digital Audio | 3.3V |
| **Status LEDs (×2)** | Green (Wi-Fi Online) / Red (Config Mode/Alert) | `Green`: **GPIO 1** \| `Red`: **GPIO 2** | Digital Output (220Ω) | 3.3V |
| **Tactile Button** | Trigger Wi-Fi configuration portal | `Button`: **GPIO 42** | Digital Input (`PULLUP`) | 3.3V |

---

## 📂 Repository Structure

    Smart-Classroom-Environment-Behavior-Analytics/
    ├── docs/                  # Hardware photography, schematics, PCB layouts, and 3D renders
    ├── esp32_code/            # Embedded C++ code for ESP32-S3 sensor acquisition
    ├── hardware_design/       # EasyEDA source schematics (.json) and PCB layout artifacts
    └── README.md              # Project documentation, architecture, and version log

---

## 📸 Visual Hardware Evolution

### 1. Proof of Concept: Initial Breadboard Verification (`v1.1`)
<div align="center">
  <img src="docs/prototype_v1.jpg" alt="Breadboard Prototype" width="550" />
  <p><i>Figure 1: Initial breadboard verification showing live ambient temperature (19.2°C) on the SSD1306 OLED with active status indicators.</i></p>
</div>

### 2. Electrical Schematic: Circuit Architecture (`v1.2`)
<div align="center">
  <img src="docs/schematic.png" alt="EasyEDA Circuit Schematic" width="750" />
  <p><i>Figure 2: Complete EasyEDA circuit schematic organizing the shared I2C telemetry bus, I2S microphone interface, and UI peripherals.</i></p>
</div>

### 3. PCB Floorplanning: Component Placement (`v1.3`)
<div align="center">
  <img src="docs/pcb_placement.png" alt="PCB Component Placement" width="650" />
  <p><i>Figure 3: Physical component floorplanning (95mm × 80mm) optimizing display clearance, sensor thermal isolation, and user control accessibility.</i></p>
</div>

### 4. Dual-Layer Copper Routing (`v1.3`)
<div align="center">
  <img src="docs/pcb_routed.png" alt="2-Layer Routed PCB" width="650" />
  <p><i>Figure 4: Completed 2-layer copper trace routing showing Top Layer (Red) and Bottom Layer (Blue) interconnects.</i></p>
</div>

### 5. Production Design: 3D Model of the Custom PCB (`v1.3`)
<div align="center">
  <img src="docs/pcb_3d.png" alt="Custom PCB 3D Render" width="650" />
  <p><i>Figure 5: Photorealistic 3D render of the custom double-sided PCB shield ready for manufacturing and modular assembly.</i></p>
</div>

---

## 📜 Version History

- **v1.0:** Initial hardware smoke test (ESP32-S3 + SSD1306 OLED + Dual LEDs).
- **v1.1:** Validated live ambient telemetry on breadboard (AHT20: 19.2°C).
- **v1.2:** Completed EasyEDA schematic (`docs/schematic.png` & `hardware_design/`) unifying all sensor modules, OLED, and push button.
- **v1.3:** Completed full 2-layer PCB engineering pipeline: component floorplanning (`docs/pcb_placement.png`), dual-layer copper routing (`docs/pcb_routed.png`), and 3D modeling (`docs/pcb_3d.png`).
- **v1.4:** Integrated Wi-Fi wireless connectivity, network status LED logic (Red=Connecting, Green=Connected), and live IP telemetry on the OLED display.
- **v1.5:** Activated INMP441 I2S acoustic microphone, implemented Peak-to-Peak noise filtering, dynamic OLED graphic VU meter, and non-blocking Wi-Fi auto-reconnect.
- **v1.6:** Launched initial Python Data Analytics dashboard (`analytics_dashboard/`) using Streamlit, Plotly, and Pandas (live KPI cards, thermal comfort gauge, and simulated telemetry trends).

---

## 👨‍💻 Author

- **Mohamed Amine Khaldi**  
  *BSc in Computer Science and Technology*  
  *Focus: Data Analytics & Intelligent Systems*
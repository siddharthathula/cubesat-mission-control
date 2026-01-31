# 🛰️ CubeSat Mission Control Dashboard

<div align="center">

![CubeSat Dashboard](images/dashboard_hero.png)

**Professional Aerospace-Grade Real-time Telemetry System**

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](https://opensource.org/licenses/MIT)
[![Arduino](https://img.shields.io/badge/Arduino-Compatible-00979D?logo=arduino)](https://www.arduino.cc/)
[![ESP32](https://img.shields.io/badge/ESP32-Supported-E7352C?logo=espressif)](https://www.espressif.com/)
[![Made with Love](https://img.shields.io/badge/Made%20with-❤️-ff69b4)](https://github.com/yourusername/cubesat-dashboard)

[Features](#-features) • [Quick Start](#-quick-start) • [Hardware](#-hardware) • [Documentation](#-documentation) • [Demo](#-live-demo)

</div>

---

## 📋 Table of Contents

- [Overview](#-overview)
- [Features](#-features)
- [System Architecture](#-system-architecture)
- [Hardware Requirements](#-hardware-requirements)
- [Software Setup](#️-software-setup)
- [Dashboard Views](#-dashboard-views)
- [API Documentation](#-api-documentation)
- [Troubleshooting](#-troubleshooting)
- [Contributing](#-contributing)
- [License](#-license)

---

## 🌟 Overview

A complete **real-time telemetry and control system** for CubeSat missions, featuring:

- **12 integrated sensors** (IMU, GPS, environmental, gas, bio-thermal)
- **LoRA 433MHz** wireless communication (up to 2km range)
- **Professional mission control dashboard** with 3D Earth tracking
- **NASA OpenMCT integration** for advanced visualization
- **ESP32-CAM live video streaming**
- **Bidirectional control** (servo/propulsion commands)

**Perfect for:**
- 🎓 University CubeSat projects
- 🏆 Hackathons and competitions
- 🚀 Aerospace education
- 🛠️ IoT telemetry demonstrations

---

## ✨ Features

### 🎯 Core Capabilities

| Feature | Description | Status |
|---------|-------------|--------|
| **Real-time Telemetry** | 5Hz update rate, <250ms latency | ✅ Production |
| **3D Globe Tracking** | Live GPS visualization with altitude | ✅ Production |
| **Multi-Sensor Suite** | 36 telemetry parameters | ✅ Production |
| **LoRA Communication** | 433MHz, 2km range | ✅ Production |
| **Video Streaming** | ESP32-CAM MJPEG stream | ✅ Production |
| **OpenMCT Integration** | NASA's mission control platform | ✅ Production |
| **Servo Control** | Real-time propulsion/TVC commands | ✅ Production |

### 📊 Dashboard Views

1. **Overview** - System health, status cards, live metrics
2. **Telemetry** - Real-time data table with all parameters
3. **Sensor Graphs** - 6 individual chart views (IMU, RGB, etc.)
4. **GPS/Navigation** - Satellite sky plot, position data
5. **Globe Tracking** - 3D Earth with satellite marker
6. **Propulsion Control** - Servo/MOSFET/thruster controls
7. **Diagnostics** - System diagnostics and event log
8. **Data Export** - CSV export functionality

### 🔬 Sensor Suite

<details>
<summary>Click to expand sensor list</summary>

**Motion & Orientation:**
- MPU6050 6-axis IMU (Accelerometer + Gyroscope)

**Environmental:**
- BMP280 (Temperature, Pressure, Altitude)
- BH1750 (High-precision ambient light)
- TCS34725 (RGB color sensor)

**Air Quality:**
- MQ135 (Air quality sensor)
- MQ7 (Carbon monoxide detection)

**Navigation:**
- NEO-6M GPS module (Position, Speed, Satellites)

**Safety:**
- PIR thermal bio-scanner (9.4μm IR detection)
- Flame sensor
- Active buzzer alert system

**Power:**
- Solar panel voltage monitor
- Battery voltage monitor

</details>

---

## 🏗️ System Architecture

```mermaid
graph TB
    A[CubeSat Transmitter<br/>ESP32 + 12 Sensors] -->|LoRA 433MHz| B[Ground Station<br/>ESP32 + LoRA]
    B -->|WiFi AP<br/>192.168.4.1| C[Mission Control Dashboard<br/>HTML/JS]
    B -->|HTTP JSON| D[NASA OpenMCT<br/>localhost:8080]
    E[ESP32-CAM<br/>10.112.78.75] -->|MJPEG Stream| C
    C -->|Control Commands| B
    B -->|LoRA Uplink| A
    
    style A fill:#ff6b6b
    style B fill:#4ecdc4
    style C fill:#45b7d1
    style D fill:#f7b731
    style E fill:#5f27cd
```

### Data Flow

1. **Sensor Acquisition** (CubeSat): ESP32 reads 12 sensors @ 1Hz
2. **LoRA Transmission**: CSV packet sent via 433MHz LoRA
3. **Ground Reception**: Ground station parses and serves via HTTP
4. **Dashboard Update**: Browser fetches JSON @ 5Hz
5. **Visualization**: Real-time charts, 3D globe, telemetry table

📄 **Detailed architecture:** [DATA_FLOW_ARCHITECTURE.md](DATA_FLOW_ARCHITECTURE.md)

---

## 🔧 Hardware Requirements

### CubeSat Transmitter
- **MCU:** ESP32 DevKit (30-pin recommended)
- **Communication:** LoRA RA-02 433MHz module
- **Sensors:**
  - MPU6050 (I2C: 0x68)
  - BMP280 (I2C: 0x76)
  - TCS34725 (I2C: 0x29)
  - BH1750 (I2C: 0x23)
  - NEO-6M GPS (UART)
  - MQ135, MQ7 (Analog)
  - PIR, Flame (Digital)
 - **Indicators:** Active buzzer, Status LED
- **Power:** 5V battery with solar panel (optional)

### Ground Station
- **MCU:** ESP32 DevKit
- **Communication:** LoRA RA-02 433MHz module
- **Network:** Creates WiFi AP "CubeSat_GroundStation"
- **Indicators:** TX/RX/Status LEDs

### Optional
- **Camera:** ESP32-CAM module for live video
- **Actuators:** SG90 servos for thrust vector control

📄 **Full wiring diagrams:** [WIRING_GUIDE.md](WIRING_GUIDE.md)

---

## 🖥️ Software Setup

### Prerequisites

```bash
# Required Software
- Arduino IDE 1.8.19 or later
- Python 3.8+ (for dashboard server)
- Node.js 16+ (for OpenMCT, optional)
- Modern web browser (Chrome/Firefox/Edge)
```

### Arduino Libraries

```cpp
// Install via Arduino Library Manager
- Adafruit MPU6050
- Adafruit BMP280
- Adafruit TCS34725
- BH1750 (by Christopher Laws)
- TinyGPS++
- LoRa (by Sandeep Mistry)
- ArduinoJson
- ESP32Servo (if using servos)
```

### Quick Start

#### 1. Upload Firmware

```bash
# Open Arduino IDE

# CubeSat Transmitter:
File → Open → sat/firmware/cubesat_transmitter.ino
Tools → Board → ESP32 Dev Module
Tools → Upload

# Ground Station:
File → Open → sat/firmware/groundstation_receiver.ino
Tools → Board → ESP32 Dev Module
Tools → Upload
```

#### 2. Connect to Ground Station WiFi

```
Network: CubeSat_GroundStation
Password: satellite2024
```

#### 3. Launch Dashboard

```bash
cd sat/custom_dashboard
python3 -m http.server 8000

# Open browser: http://localhost:8000/
```

#### 4. (Optional) Launch OpenMCT

```bash
cd ~/openmct
npm start

# Open browser: http://localhost:8080/
```

📄 **Detailed setup:** [firmware/SETUP_GUIDE.md](firmware/SETUP_GUIDE.md)

---

## 📸 Dashboard Views

### Mission Control Overview
![Overview](images/dashboard_overview.png)
*Real-time system health, status cards, and live telemetry display*

### 3D Globe Tracking
![Globe](images/globe_tracking.png)
*Interactive 3D Earth with GPS satellite marker and realistic altitude visualization*

### GPS Navigation
![GPS](images/gps_navigation.png)
*Satellite sky plot and precise position data*

### Sensor Graphs
![Graphs](images/sensor_graphs.png)
*Real-time charts for all sensor data streams*

### Propulsion Control
![Propulsion](images/propulsion_control.png)
*Servo/MOSFET/thruster command interface*

---

## 📡 API Documentation

### Telemetry Endpoint

```javascript
// GET http://192.168.4.1/telemetry
{
  "timestamp": 1674123456789,
  "packet_id": 1234,
  
  // Motion
  "accel_x": 0.12, "accel_y": -0.05, "accel_z": 9.76,
  "gyro_x": 0.5, "gyro_y": -0.3, "gyro_z": 0.1,
  
  // Environment
  "temperature": 31.8,
  "pressure": 1013.2,
  "altitude": 507.4,
  "light_lux": 450.3,
  "ambient_light_lux": 452.1,
  
  // GPS
  "gps_lat": 17.51951,
  "gps_lon": 78.35701,
  "gps_alt": 587.0,
  "gps_speed": 0.2,
  "gps_sats": 7,
  "gps_lock": 1,
  
  // Air Quality
  "mq135_air_quality": 245,
  "mq7_co": 128,
  
  // Color
  "color_r": 156, "color_g": 189, "color_b": 203,
  
  // Power
  "voltage_solar": 8.4,
  "voltage_bat": 11.2,
  
  // Safety
  "pir_motion": 0,
  "flame_detected": 0,
  
  // Link Quality
  "rssi": -75,
  "snr": 45.0
}
```

### Control Commands

```javascript
// POST http://192.168.4.1/servo
{
  "servo": "left",  // "left" or "right"
  "angle": 90       // 0-180 degrees
}

// Response
{
  "status": "ok",
  "servo": "left",
  "angle": 90
}
```

---

## 🛠️ Troubleshooting

### Common Issues

<details>
<summary><b>Dashboard shows "No Data" or "Disconnected"</b></summary>

**Solution:**
1. Check ground station is powered on
2. Verify WiFi connection to "CubeSat_GroundStation"
3. Test endpoint: `http://192.168.4.1/telemetry` in browser
4. Check serial monitor for LoRA packets received

</details>

<details>
<summary><b>GPS shows "NO FIX" or 0 satellites</b></summary>

**Solution:**
- GPS modules require **clear view of sky** (outdoors)
- Allow 2-15 minutes for first fix (cold start)
- Indoors = no fix (expected behavior)
- Check GPS antenna connection

</details>

<details>
<summary><b>Camera stream not showing</b></summary>

**Solution:**
1. Verify ESP32-CAM is powered and on network
2. Check stream URL matches: `http://10.112.78.75/stream`
3. Test camera directly in browser: `http://10.112.78.75/`
4. Hard refresh dashboard: `Ctrl+Shift+R`

</details>

<details>
<summary><b>LoRA not receiving packets</b></summary>

**Solution:**
- Check LoRA antenna connections (both TX and RX)
- Verify both modules on same frequency (433MHz)
- Check bandwidth/spreading factor match
- Serial monitor should show "📦 Received:"
- Max range without line-of-sight: ~500m

</details>

📄 **Full troubleshooting guide:** [TESTING_GUIDE.md](TESTING_GUIDE.md)

---

## 📚 Documentation

| Document | Description |
|----------|-------------|
| [SETUP_GUIDE.md](firmware/SETUP_GUIDE.md) | Complete installation instructions |
| [WIRING_GUIDE.md](WIRING_GUIDE.md) | Hardware connections and pin assignments |
| [DATA_FLOW_ARCHITECTURE.md](DATA_FLOW_ARCHITECTURE.md) | System architecture deep-dive |
| [BIDIRECTIONAL_CONTROL_GUIDE.md](BIDIRECTIONAL_CONTROL_GUIDE.md) | Servo/MOSFET control implementation |
| [START_OPENMCT.md](START_OPENMCT.md) | OpenMCT setup and usage |
| [TESTING_GUIDE.md](TESTING_GUIDE.md) | Testing procedures and troubleshooting |
| [BONUS_FEATURES.md](BONUS_FEATURES.md) | Jury presentation strategies |

---

## 🎯 Technical Specifications

### Performance Metrics

| Metric | Value |
|--------|-------|
| **Telemetry Update Rate** | 5 Hz (200ms intervals) |
| **LoRA Packet Rate** | 1 Hz (1 packet/second) |
| **End-to-End Latency** | ~250ms (sensor → dashboard) |
| **LoRA Range (Line-of-Sight)** | Up to 2 km |
| **WiFi Range** | ~100m |
| **Dashboard Load Time** | <2 seconds |
| **Total Telemetry Parameters** | 36 |
| **Supported Browsers** | Chrome, Firefox, Edge (latest) |

### Power Consumption

- **CubeSat Transmitter:** ~350mA @ 5V (1.75W)
- **Ground Station:** ~300mA @ 5V (1.5W)
- **ESP32-CAM:** ~180mA @ 5V (0.9W)

---

## 🎥 Live Demo

### Video Walkthrough
[![YouTube Demo](https://img.youtube.com/vi/YOUR_VIDEO_ID/0.jpg)](https://www.youtube.com/watch?v=YOUR_VIDEO_ID)

### Online Demo (Read-Only)
🔗 [https://your-demo-link.com](https://your-demo-link.com)

---

## 🤝 Contributing

Contributions are welcome! Please follow these steps:

1. Fork the repository
2. Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. Push to the branch (`git push origin feature/AmazingFeature`)
5. Open a Pull Request

### Development Guidelines

- Follow existing code style
- Test all changes before submitting
- Update documentation for new features
- Add comments for complex logic

---

## 🏆 Acknowledgments

- **NASA OpenMCT** - Open-source mission control framework
- **Globe.gl** - 3D globe visualization library
- **Chart.js** - Beautiful charting library
- **Font Awesome** - Icon library
- **Arduino Community** - ESP32 and sensor libraries

---

## 📜 License

This project is licensed under the **MIT License** - see the [LICENSE](LICENSE) file for details.

```
MIT License

Copyright (c) 2026 CubeSat Mission Control Dashboard

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell...
```

---

## 📞 Contact & Support

- **Issues:** [GitHub Issues](https://github.com/yourusername/cubesat-dashboard/issues)
- **Discussions:** [GitHub Discussions](https://github.com/yourusername/cubesat-dashboard/discussions)
- **Email:** your.email@example.com

---

## 🌟 Star History

[![Star History Chart](https://api.star-history.com/svg?repos=yourusername/cubesat-dashboard&type=Date)](https://star-history.com/#yourusername/cubesat-dashboard&Date)

---

<div align="center">

**Made with ❤️ for the aerospace community**

[⬆ Back to Top](#️-cubesat-mission-control-dashboard)

</div>

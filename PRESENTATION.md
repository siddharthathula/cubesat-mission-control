% Project VIVITSU: The Open-Source "EduSat"
% Team CubeSat
% Hackathon 2026

# The Problem: Space Education is Expensive

- **Standard CubeSat Kits:** $5,000+
- **Barrier:** Only elite universities can afford them.
- **Result:** Students learn theory, but never touch hardware.
- **The Gap:** We need a "Textbook Price" satellite.

# The Solution: Project VIVITSU

- **Cost:** <$50 Total Bill of Materials.
- **Philosophy:** 100% Free & Open Source (FOSS).
- **Architecture:** Dual-Link Telemetry System.
- **Goal:** Democratizing Space Research for every student.

# System Architecture: The Dual-Link Advantage

We innovate by using **two** parallel communication links for redundancy and speed.

1.  **Long Range Link (LoRa 433MHz):**
    -   *Satellite ESP32* -> *Ground Station ESP32* -> *NASA Open MCT*
    -   Range: 5km+
    -   Purpose: Reliable, long-distance telemetry.

2.  **Low Latency Link (ESP-NOW):**
    -   *Satellite ESP32* -> *Ground ESP8266* -> *Custom Dashboard*
    -   Latency: <10ms
    -   Purpose: High-speed real-time control & visualization.

# Hardware Overview: The 1U "Terrestrial" CubeSat

- **OBC:** ESP32 DevKit V1 (Dual Core 240MHz).
- **Secondary Comms:** ESP8266 (ESP-NOW Receiver).
- **Visuals:** ESP32-CAM (Earth Observation).
- **Power:** Li-Ion Battery + 4x Solar Panels.
- **Structure:** Custom 3D Printed Rails + PCB Faceplates.

# Ionic Propulsion System: The "Sci-Fi" Reality

Project VIVITSU features an experimental **Ionic Thruster** demonstration unit.

-   **Principle:** High Voltage Electrohydrodynamic (EHD) Thrust.
-   **High Voltage Generators:** Controlled by dual MOSFETs (L/R) via ESP32 PWM.
-   **Thrust Vector Control (TVC):** Two micro-servos physically tilt the emitter arrays to steer the satellite.
-   **Result:** Silent, propellant-less propulsion concept for orbital maneuvering.

# The Scientific Payload: 19 Sensors

A complete research suite in 10cm x 10cm.

-   **ADCS:** MPU-6050 (6-Axis Gyro/Accel).
-   **Environmental:** BMP-280 (Altitude/Pressure), BH1750 (Ambient Light).
-   **Safety:** MQ-135 (Air Quality), MQ-7 (CO), Flame Sensor.
-   **Life Detection:** PIR Motion Sensor.
-   **Spectral:** TCS-34725 (RGB Surface Analysis).

# Software Stack: 100% Open Source

-   **Firmware:** C++ (Arduino Framework).
-   **Ground Station:** Python (Serial Bridge).
-   **Mission Control:** NASA Open MCT (Web-based).
-   **Custom UI:** Dedicated Low-Latency Dashboard.
-   **OS:** Ubuntu Linux.

# NASA Open MCT Integration

-   We use the **actual software** used by NASA mission control.
-   Real-time plotting of all 19 data points.
-   Historical data analysis.
-   Supported by our Python Bridge API.

# Cost Breakdown: $41.00 Total

| Component | Cost |
| :--- | :--- |
| ESP32 Main Board | $5.00 |
| LoRa Module (RA-02) | $4.00 |
| ESP8266 (Receiver 2) | $3.00 |
| Sensor Array (19 sensors) | ~$22.00 |
| PCB & 3D Print | $7.00 |
| **Total** | **~$41.00** |

# Future Roadmap

1.  **Mesh Networking:** Swarm behavior using ESP-NOW.
2.  **Edge AI:** TensorFlow Lite running on the ESP32 for fire detection.
3.  **High Altitude Balloon:** Stratospheric launch test.

# Conclusion

-   **Open Source.**
-   **Affordable.**
-   **Educational.**

**Team CubeSat**
*To the Stars, Openly.*

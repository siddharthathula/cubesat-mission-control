# CubeSat PCB Hardware Connections

This document details the wiring connections for the ESP32-based CubeSat, including the **Ionic Thruster Propulsion System**.

## 1. Main Controller (OBC)
*   **Microcontroller:** ESP32 DevKit V1

## 2. Power & Actuators (Ionic Propulsion)
The Ionic Thruster system uses high-voltage generators controlled by MOSFETs, with Servos for Thrust Vector Control (TVC).

| Component | ESP32 Pin | Description |
| :--- | :--- | :--- |
| **Left HV MOSFET** | `GPIO 12` | Controls Left High Voltage Generator (PWM/On-Off) |
| **Right HV MOSFET** | `GPIO 13` | Controls Right High Voltage Generator (PWM/On-Off) |
| **Left TVC Servo** | `GPIO 15` | Rotates Left Thruster (PWM) |
| **Right TVC Servo** | `GPIO 16` | Rotates Right Thruster (PWM) |

> **⚠️ SAFETY WARNING:** High Voltage Generators produce dangerous voltages. Ensure MOSFETs are rated for the switching current and use optocouplers if necessary to isolate the ESP32.

## 3. Communication Modules

| Module | ESP32 Pin | Function |
| :--- | :--- | :--- |
| **LoRa RA-02 (SX1278)** | `GPIO 5` | NSS (Chip Select) |
| | `GPIO 14` | RESET |
| | `GPIO 2` | DIO0 (Interrupt) |
| | `GPIO 23` | MOSI |
| | `GPIO 19` | MISO |
| | `GPIO 18` | SCK |
| **ESP8266 (ESP-NOW)** | `Rx/Tx` | Optional UART bridge or standalone |

## 4. I2C Sensor Array (Bus 0)
All these sensors share the same I2C bus (`SDA = GPIO 21`, `SCL = GPIO 22`).

| Sensor | Address | Function |
| :--- | :--- | :--- |
| **MPU-6050** | `0x68` | Gyroscope & Accelerometer |
| **BMP-280** | `0x76` | Altitude, Pressure, Temperature |
| **TCS-34725** | `0x29` | RGB Color / Spectral Sensor |
| **BH1750** | `0x23` | Digital Ambient Light Sensor (Lux) |

## 5. Analog & Digital Sensors

| Sensor | ESP32 Pin | Type |
| :--- | :--- | :--- |
| **MQ-135** (Air Quality) | `GPIO 34` | Analog Input (Input Only Pin) |
| **MQ-7** (CO Gas) | `GPIO 35` | Analog Input (Input Only Pin) |
| **Voltage Mon 1** (Solar) | `GPIO 36` | Analog Input (VP) |
| **Voltage Mon 2** (Bat) | `GPIO 39` | Analog Input (VN) |
| **PIR Motion** | `GPIO 27` | Digital Input |
| **Flame Sensor** | `GPIO 4` | Digital Input |

## PCB Design Notes
1.  **Power Rails:** Create a solid 5V rail for Servos/LoRa and a 3.3V rail for ESP32/Sensors.
2.  **Isolation:** Keep High Voltage MOSFET traces far away from sensitive sensor lines (ADC/I2C).
3.  **Antenna:** Place the LoRa antenna connector at the edge of the PCB, away from noise sources (Buck converters/HV).

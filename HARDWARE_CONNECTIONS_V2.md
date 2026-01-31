# CubeSat Hardware Connections V2.0

Updated pinout to support **GPS**, **Ionic Thrusters**, and **WiFi (ESP-NOW)** simultaneously.

## 1. Core Module (ESP32 DevKit V1)
-   **Microcontroller:** ESP32-WROOM-32
-   **WiFi Mode:** Station (STA) for ESP-NOW & Local Dashboard

## 2. Communication Modules

| Module | ESP32 Pin | Function |
| :--- | :--- | :--- |
| **LoRa RA-02 (SX1278)** | `GPIO 5` | NSS (Chip Select) |
| | `GPIO 14` | RESET |
| | `GPIO 2` | DIO0 (Interrupt) |
| | `GPIO 23` | MOSI |
| | `GPIO 19` | MISO |
| | `GPIO 18` | SCK |
| **NEO-6M GPS** | `GPIO 16` | RX2 (Connect to GPS TX) |
| | `GPIO 17` | TX2 (Connect to GPS RX) |

## 3. Ionic Propulsion (Actuators)

| Component | ESP32 Pin | Function |
| :--- | :--- | :--- |
| **Left HV MOSFET** | `GPIO 12` | PWM Control (High Voltage) |
| **Right HV MOSFET** | `GPIO 13` | PWM Control (High Voltage) |
| **Left TVC Servo** | `GPIO 32` | PWM (Angle Control) |
| **Right TVC Servo** | `GPIO 33` | PWM (Angle Control) |

*(Note: Moved Servos to GPIO 32/33 to free up UART2 for GPS)*

## 4. I2C Sensor Array (Bus 0)
`SDA = GPIO 21`, `SCL = GPIO 22`

| Sensor | Address | Function |
| :--- | :--- | :--- |
| **MPU-6050** | `0x68` | Gyroscope & Accelerometer |
| **BMP-280** | `0x76` | Altitude, Pressure, Temperature |
| **TCS-34725** | `0x29` | RGB Spectral Sensor |
| **BH1750** | `0x23` | Ambient Light (Lux) |

## 5. Analog & Digital Sensors
*Note: ADC2 pins (GPIO 0, 2, 4, 12, 13, 14, 15, 25, 26, 27) cannot be used as Analog Inputs when WiFi is active. We use ADC1 only for analog reads.*

| Sensor | ESP32 Pin | Type | ADC Bank |
| :--- | :--- | :--- | :--- |
| **MQ-135** (Air Quality) | `GPIO 34` | Analog Input | ADC1_CH6 |
| **MQ-7** (CO Gas) | `GPIO 35` | Analog Input | ADC1_CH7 |
| **Solar Voltage** | `GPIO 36` | Analog Input (VP) | ADC1_CH0 |
| **Battery Voltage** | `GPIO 39` | Analog Input (VN) | ADC1_CH3 |
| **PIR Motion** | `GPIO 27` | Digital Input | N/A |
| **Flame** | `GPIO 4` | Digital Input | N/A |

## 6. Camera Module (External)
-   **ESP32-CAM**: Functions as a standalone WiFi IP Camera.
-   **Stream URL**: Typically `http://192.168.4.1:81/stream` (or similar depending on firmware).
-   **Dashboard Integration**: Via `<iframe>` pointing to the stream URL.

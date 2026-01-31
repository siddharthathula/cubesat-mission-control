# CubeSat Firmware - Arduino IDE Setup Guide

## 📋 Prerequisites

### Required Hardware
- **2x ESP32 DevKit** (or ESP32-WROOM-32)
- **2x LoRA SX1278 433MHz modules**
- **Satellite sensors:**
  - MPU6050 (I2C accelerometer + gyroscope)
  - BMP280 (I2C temperature + pressure)
  - TCS34725 (I2C RGB color sensor)
  - **BH1750 (I2C ambient light sensor)** ← NEW!
  - NEO-6M GPS module (UART)
  - MQ135 air quality sensor (analog)
  - MQ7 CO sensor (analog)
  - PIR motion sensor (digital)
  - Flame sensor (digital)
  - Buzzer (digital output)
  - 2x voltage dividers (for solar/battery monitoring)

### Required Arduino Libraries
Install via **Tools → Manage Libraries**:

```
1. LoRa by Sandeep Mistry (v0.8.0+)
2. Adafruit BMP280 Library (v2.6.0+)
3. Adafruit TCS34725 (v1.4.0+)
4. MPU6050_light by rfetick (v1.1.0+)
5. TinyGPSPlus by Mikal Hart (v1.0.3+)
6. BH1750 by Christopher Laws (v1.3.0+)  ← NEW!
7. ArduinoJson by Benoit Blanchon (v6.21.0+)
8. WiFi (built-in for ESP32)
9. WebServer (built-in for ESP32)
10. ESPmDNS (built-in for ESP32)
```

---

## 🛰️ Satellite Transmitter Setup

### File: `cubesat_transmitter.ino`

### 1. Wiring Diagram

```
ESP32 SATELLITE
├─ LoRA SX1278
│  ├─ VCC → 3.3V
│  ├─ GND → GND
│  ├─ SCK → GPIO 5
│  ├─ MISO → GPIO 19
│  ├─ MOSI → GPIO 27
│  ├─ CS → GPIO 18
│  ├─ RST → GPIO 14
│  └─ IRQ (DIO0) → GPIO 26
│
├─ MPU6050 (I2C)
│  ├─ VCC → 3.3V
│  ├─ GND → GND
│  ├─ SDA → GPIO 21
│  └─ SCL → GPIO 22
│
├─ BMP280 (I2C)
│  ├─ VCC → 3.3V
│  ├─ GND → GND
│  ├─ SDA → GPIO 21
│  └─ SCL → GPIO 22
│
├─ TCS34725 (I2C)
│  ├─ VCC → 3.3V
│  ├─ GND → GND
│  ├─ SDA → GPIO 21
│  └─ SCL → GPIO 22
│
├─ BH1750 (I2C)  ← NEW!
│  ├─ VCC → 3.3V
│  ├─ GND → GND
│  ├─ SDA → GPIO 21
│  └─ SCL → GPIO 22
│
├─ GPS NEO-6M
│  ├─ VCC → 5V (or 3.3V)
│  ├─ GND → GND
│  ├─ TX → GPIO 16 (ESP32 RX)
│  └─ RX → GPIO 17 (ESP32 TX)
│
├─ MQ135 → GPIO 34 (analog)
├─ MQ7 → GPIO 35 (analog)
├─ Solar Voltage Divider → GPIO 32 (analog)
├─ Battery Voltage Divider → GPIO 33 (analog)
├─ PIR Sensor → GPIO 13 (digital)
├─ Flame Sensor → GPIO 12 (digital)
├─ Buzzer → GPIO 15 (digital output)  ← NEW!
└─ Status LED → GPIO 2 (built-in)
```

### 2. Upload Steps

1. Open `cubesat_transmitter.ino` in Arduino IDE
2. Select **Tools → Board → ESP32 Arduino → ESP32 Dev Module**
3. Select your COM port
4. Click **Upload**
5. Open **Serial Monitor** (115200 baud)

### 3. Expected Output

```
╔═══════════════════════════════════════╗
║   CUBESAT SATELLITE TRANSMITTER      ║
║   Initializing Systems...            ║
╚═══════════════════════════════════════╝

✓ BMP280 sensor initialized
✓ TCS34725 RGB sensor initialized
✓ MPU6050 IMU initialized
✓ BH1750 ambient light sensor initialized
✓ GPS UART initialized
✓ LoRA 433MHz initialized

[SATELLITE] All systems operational!
[SATELLITE] Beginning telemetry transmission...

[TX #1] Alt: 120.5m | Temp: 25.4°C | GPS: 8 sats | Solar: 2.48V
[TX #2] Alt: 120.6m | Temp: 25.4°C | GPS: 8 sats | Solar: 2.49V
```

---

## 📡 Ground Station Receiver Setup

### File: `groundstation_receiver.ino`

### 1. Wiring Diagram

```
ESP32 GROUND STATION
├─ LoRA SX1278
│  ├─ VCC → 3.3V
│  ├─ GND → GND
│  ├─ SCK → GPIO 5
│  ├─ MISO → GPIO 19
│  ├─ MOSI → GPIO 27
│  ├─ CS → GPIO 18
│  ├─ RST → GPIO 14
│  └─ IRQ (DIO0) → GPIO 26
│
├─ Status LED → GPIO 2 (built-in)
└─ RX LED → GPIO 4 (optional)
```

### 2. Upload Steps

1. Open `groundstation_receiver.ino` in Arduino IDE
2. Select **Tools → Board → ESP32 Arduino → ESP32 Dev Module**
3. Select your COM port
4. Click **Upload**
5. Open **Serial Monitor** (115200 baud)

### 3. Expected Output

```
╔═══════════════════════════════════════╗
║   CUBESAT GROUND STATION RECEIVER    ║
║   ESP32 LoRA + HTTP Server           ║
╚═══════════════════════════════════════╝

✓ LoRA 433MHz initialized

[WiFi] Creating Access Point: CubeSat_GroundStation
[WiFi] AP IP Address: 192.168.4.1
[mDNS] Accessible at: http://cubesat.local
[HTTP] Server started on port 80

╔═══════════════════════════════════════╗
║  DASHBOARDS:                         ║
║  • Custom:  http://192.168.4.1       ║
║  • OpenMCT: http://192.168.4.1/openmct ║
╚═══════════════════════════════════════╝

[RECEIVER] Ready to receive telemetry...

[RX #1] RSSI: -65 dBm | SNR: 9.5 dB | Alt: 120.5m | Temp: 25.4°C
[RX #2] RSSI: -66 dBm | SNR: 9.3 dB | Alt: 120.6m | Temp: 25.4°C
```

---

## 🌐 Dashboard Access

### 1. Connect to WiFi
- **SSID:** `CubeSat_GroundStation`
- **Password:** `satellite2024`

### 2. Open Dashboards

**Custom Dashboard:**
```
http://192.168.4.1
```

**NASA OpenMCT:**
```
http://192.168.4.1
```
(Configure OpenMCT plugin to use `http://192.168.4.1/telemetry`)

### 3. API Endpoints

```
GET /telemetry    → Real-time JSON data
GET /stats        → Session statistics
GET /health       → System health check
```

---

## 🔧 Troubleshooting

### LoRA Not Working
- Check wiring (especially CS, RST, IRQ pins)
- Verify both modules use same frequency (433E6)
- Check sync word matches (0x12)
- Try reducing distance to < 10m for testing

### No WiFi AP
- ESP32 may need restart after first upload
- Check serial monitor for IP address
- Try accessing `http://192.168.4.1` directly

### Sensors Not Reading
- **I2C:** Check SDA/SCL connections and pull-up resistors
- **GPS:** May take 2-5 minutes to get satellite lock outdoors
- **Analog:** Ensure voltage dividers don't exceed 3.3V

### Dashboard Shows No Data
- Verify `/telemetry` endpoint returns JSON
- Check browser console for errors
- Ensure ground station is receiving packets (check serial monitor)

---

## ⚙️ Configuration Options

### Transmitter

Change transmission interval:
```cpp
// In loop()
delay(1000);  // Change to 500 for 2 packets/sec
```

### Receiver

Change WiFi credentials:
```cpp
const char* ap_ssid = "YourNetworkName";
const char* ap_password = "YourPassword";
```

Change HTTP port:
```cpp
WebServer server(8080);  // Default is 80
```

---

## 📊 Data Format

### CSV (LoRA Transmission)
```csv
timestamp,packet_id,accel_x,accel_y,accel_z,gyro_x,gyro_y,gyro_z,
temperature,pressure,altitude,mq135,mq7,color_r,color_g,color_b,
lux,voltage_solar,voltage_bat,gps_lat,gps_lon,gps_alt,gps_speed,
gps_sats,gps_lock,pir,flame
```

### JSON (HTTP Response)
```json
{
  "timestamp": 123456,
  "packet_id": 42,
  "accel_x": 0.12,
  "temperature": 25.4,
  "gps_lat": 28.613900,
  "rssi": -65,
  ...
}
```

---

## 🚀 Quick Start Commands

### 1. Flash Satellite
```bash
# In Arduino IDE
Tools → Board → ESP32 Dev Module
Tools → Port → /dev/ttyUSB0 (or COM3 on Windows)
Sketch → Upload
```

### 2. Flash Ground Station
```bash
# Same as above, different .ino file
```

### 3. Test System
```bash
# 1. Power both ESP32s
# 2. Check serial monitors for initialization
# 3. Connect phone/laptop to "CubeSat_GroundStation" WiFi
# 4. Open http://192.168.4.1
# 5. Verify data is updating
```

---

**Your CubeSat system is ready to fly! 🛸**

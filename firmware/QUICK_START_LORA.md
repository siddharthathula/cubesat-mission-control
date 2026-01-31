# Quick Setup - LoRA Communication

## 🎯 3-Step Setup

### **Step 1: Upload Transmitter**
```
ESP32 #1 (Satellite)
├─ Open: cubesat_transmitter.ino
├─ Upload (hold BOOT button)
└─ Serial Monitor: Should show "Transmitting packet #..."
```

### **Step 2: Upload Receiver**
```
ESP32 #2 (Ground Station)
├─ Open: groundstation_receiver.ino  
├─ Upload (hold BOOT button)
└─ Serial Monitor: Should show "WiFi AP started"
```

### **Step 3: View Dashboard**
```
1. Connect to WiFi: "CubeSat_GroundStation" (password: satellite2024)
2. Open browser: http://192.168.4.1
3. See live telemetry data streaming!
```

---

## 📊 Data Flow

```
TRANSMITTER (ESP32 #1)
    ↓
Read 36 sensor values
    ↓
Convert to CSV format
    ↓
Send via LoRA 433MHz ≈≈≈≈≈≈≈≈≈≈≈≈≈>
                                 ↓
                           RECEIVER (ESP32 #2)
                                 ↓
                           Parse CSV packet
                                 ↓
                           Store in memory
                                 ↓
                        Serve via HTTP (port 80)
                                 ↓
                        DASHBOARD (Browser)
                          http://192.168.4.1
```

---

## 🔧 Important Updates Made

### ✅ **Voltage Conversion Fixed**

**Your Hardware:**
- **4 solar panels** (6.5V each, parallel) → 15kΩ + 10kΩ divider
- **2 battery cells** (3.7V each, parallel) → 10kΩ + 10kΩ divider

**Code Change:**
```cpp
// OLD (wrong):
telemetry.voltage_solar = analogRead(PIN_SOLAR);  // Raw ADC 0-4095

// NEW (correct):
telemetry.voltage_solar = readVoltageWithDivider(PIN_SOLAR, 2.5);  // 6.23V
telemetry.voltage_bat = readVoltageWithDivider(PIN_BATTERY, 2.0);  // 3.95V
```

Now you get **actual voltage in Volts**, not raw ADC values!

---

## 🎨 CSV Packet Format

**36 parameters per packet:**

```csv
timestamp, packet_id,
accel_x, accel_y, accel_z,        ← MPU6050 accelerometer
gyro_x, gyro_y, gyro_z,           ← MPU6050 gyroscope  
temperature, pressure, altitude,   ← BMP280
mq135, mq7,                        ← Air quality
r, g, b, lux,                      ← TCS34725 color
ambient_light_lux,                 ← BH1750 light
voltage_solar, voltage_bat,        ← Power (now in Volts!)
gps_lat, gps_lon, gps_alt, gps_speed, gps_sats, gps_lock,
pir, flame,                        ← Safety sensors
rssi, snr                          ← Signal quality
```

**Example:**
```
45321,1234,-0.12,0.08,9.85,0.51,-0.23,0.12,25.3,1013.2,125.4,1245,867,5234,6012,4532,3421,5678.5,6.23,3.95,28.6123,77.2345,650.2,0.0,8,1,0,0,-45,9.5
```

---

## 📡 Expected Serial Output

### **Transmitter (ESP32 #1):**
```
╔═══════════════════════════════════════╗
║    CUBESAT SATELLITE TRANSMITTER      ║
╚═══════════════════════════════════════╝

✓ MPU6050 IMU initialized
✓ BMP280 sensor initialized
✓ TCS34725 RGB sensor initialized
✓ BH1750 ambient light sensor initialized
✓ GPS UART initialized
✓ LoRA 433MHz initialized

🛰️ CubeSat ready for transmission!

Transmitting packet #1
  Solar: 6.23V | Battery: 3.95V (Good)
  Temp: 25.3°C | Altitude: 125.4m
  
Transmitting packet #2
  Solar: 6.18V | Battery: 3.93V (Good)
  Temp: 25.4°C | Altitude: 125.5m
```

### **Receiver (ESP32 #2):**
```
╔═══════════════════════════════════════╗
║   CUBESAT GROUND STATION RECEIVER    ║
╚═══════════════════════════════════════╝

✓ LoRA 433MHz initialized
✓ WiFi AP started: CubeSat_GroundStation
✓ IP Address: 192.168.4.1
✓ HTTP server started on port 80

📡 Listening for LoRA packets...

📦 Packet #1 received
   RSSI: -45 dBm | SNR: 9.5 dB
   Solar: 6.23V | Battery: 3.95V
   
📦 Packet #2 received
   RSSI: -46 dBm | SNR: 9.2 dB
   Solar: 6.18V | Battery: 3.93V
```

---

## ⚡ Quick Reference

**WiFi Credentials:**
- SSID: `CubeSat_GroundStation`
- Password: `satellite2024`

**Dashboard URL:**
- Main: `http://192.168.4.1/`
- Telemetry JSON: `http://192.168.4.1/telemetry`
- Stats: `http://192.168.4.1/stats`

**LoRA Settings:**
- Frequency: `433 MHz`
- Spreading Factor: `7`
- Bandwidth: `125 kHz`
- TX Power: `20 dBm`

**Transmission Interval:**
- `1 second` (1 packet per second)

**Voltage Ranges:**
- Solar: `0-6.5V` (4 panels parallel)
- Battery: `3.0-4.2V` (2 cells parallel)

---

## 🚨 Troubleshooting

**No packets received?**
```
1. Check antennas connected
2. Distance < 1m for initial test
3. Verify same frequency (433E6) on both
4. Both show LoRA initialized ✓
```

**Voltage shows 0.00V?**
```
1. Check resistors (15kΩ, 10kΩ)
2. Verify solar/battery connected
3. Measure with multimeter
4. Compare with multimeter reading
```

**Dashboard not loading?**
```
1. Connected to correct WiFi?
2. Try http://192.168.4.1 (not https)
3. Receiver serial shows "HTTP server started"?
4. Reboot receiver ESP32
```

---

**Your complete LoRA communication system is ready to fly! 🚀📡**

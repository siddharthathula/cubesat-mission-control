# CubeSat LoRA Communication - Complete Setup Guide

## 📡 System Overview

**Two ESP32 boards communicating via LoRA SX1278 433MHz:**

```
┌─────────────────────────────┐         LoRA 433MHz         ┌──────────────────────────────┐
│   CUBESAT (Transmitter)     │  ≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈  │   GROUND STATION (Receiver)  │
│   ESP32 + LoRA SX1278       │                             │   ESP32 + LoRA SX1278        │
├─────────────────────────────┤                             ├──────────────────────────────┤
│  • 12 Sensors               │                             │  • WiFi Access Point         │
│  • Collects data every 1s   │  ───── CSV Data ──────►     │  • HTTP Server (port 80)     │
│  • Transmits via LoRA       │                             │  • Serves JSON /telemetry    │
│  • CSV format packet        │                             │  • Web Dashboard             │
└─────────────────────────────┘                             └──────────────────────────────┘
```

---

## 📋 Your Hardware

### **CUBESAT (Transmitter Board)**

**Sensors:**
- **I2C (4):** MPU6050, BMP280, TCS34725, BH1750 (SDA=21, SCL=22)
- **GPS:** NEO-6M (UART TX→16, RX→17)
- **Analog (4):** MQ135 (34), MQ7 (35), Solar (32), Battery (33)
- **Digital (2):** PIR (13), Flame (12)
- **Output:** Buzzer (15), LED (2)

**Power:**
- **Solar:** 4× panels @ 6.5V (parallel) → 15kΩ + 10kΩ divider → GPIO 32
- **Battery:** 2× 3.7V cells (parallel) → 10kΩ + 10kΩ divider → GPIO 33

**Communication:**
- **LoRA SX1278:** 433MHz (CS=18, RST=14, IRQ=26, MOSI=27, MISO=19, SCK=5)

### **GROUND STATION (Receiver Board)** 

**Components:**
- **LoRA SX1278:** Same pins as transmitter
- **WiFi:** Creates Access Point "CubeSat_GroundStation"
- **HTTP Server:** Port 80 (serves telemetry data)
- **LED:** Status (2), RX indicator (4)

---

## 🚀 Quick Start Guide

### **Step 1: Upload Transmitter Code**

```
1. Open Arduino IDE
2. File → Open → cubesat_transmitter.ino
3. Board: ESP32 Dev Module
4. Upload Speed: 115200 ← IMPORTANT!
5. Port: /dev/ttyACM0 (or your port)
6. Click Upload (hold BOOT button when "Connecting...")
```

**What it does:**
- Initializes all 12 sensors
- Reads sensor data every 1 second
- Transmits via LoRA in CSV format
- Sounds buzzer if flame detected or temp > 50°C

### **Step 2: Upload Receiver Code**

```
1. Use DIFFERENT ESP32 board!
2. File → Open → groundstation_receiver.ino
3. Same settings as transmitter
4. Upload (hold BOOT when "Connecting...")
```

**What it does:**
- Listens for LoRA packets
- Parses CSV data
- Creates WiFi AP: "CubeSat_GroundStation"
- Serves data at http://192.168.4.1

### **Step 3: Connect to Dashboard**

```
1. Connect phone/computer to WiFi:
   SSID: CubeSat_GroundStation
   Password: satellite2024

2. Open browser:
   http://192.168.4.1

3. You should see:
   • Dashboard with live sensor data
   • 3D globe with GPS position
   • Graphs and gauges
   • Camera feed (if ESP32-CAM connected)
```

---

## 📦 CSV Data Format

### **Packet Structure**

**36 parameters transmitted as CSV:**

```csv
timestamp,packet_id,accel_x,accel_y,accel_z,gyro_x,gyro_y,gyro_z,temp,pressure,altitude,mq135,mq7,r,g,b,lux,amb_lux,v_solar,v_bat,lat,lon,alt,speed,sats,lock,pir,flame,rssi,snr
```

**Example Packet:**
```csv
45321,1234,-0.12,0.08,9.85,0.51,-0.23,0.12,25.3,1013.2,125.4,1245,867,5234,6012,4532,3421,5678.5,6.23,3.95,28.6123,77.2345,650.2,0.0,8,1,0,0,-45,9.5
```

### **Data Types**

| Parameter | Type | Unit | Example |
|-----------|------|------|---------|
| timestamp | uint32 | ms | 45321 |
| packet_id | uint16 | - | 1234 |
| accel_x/y/z | float | m/s² | 9.85 |
| gyro_x/y/z | float | °/s | 0.51 |
| temperature | float | °C | 25.3 |
| pressure | float | hPa | 1013.2 |
| altitude | float | m | 125.4 |
| mq135 | uint16 | ppm | 1245 |
| mq7 | uint16 | ppm | 867 |
| color_r/g/b | uint16 | ADU | 5234 |
| light_lux | uint16 | lux | 3421 |
| **ambient_light_lux** | **float** | **lux** | **5678.5** |
| **voltage_solar** | **float** | **V** | **6.23** ✨ |
| **voltage_bat** | **float** | **V** | **3.95** ✨ |
| gps_lat | float | ° | 28.6123 |
| gps_lon | float | ° | 77.2345 |
| gps_alt | float | m | 650.2 |
| gps_speed | float | km/h | 0.0 |
| gps_sats | uint8 | - | 8 |
| gps_lock | uint8 | - | 1 |
| pir_motion | uint8 | 0/1 | 0 |
| flame_detected | uint8 | 0/1 | 0 |
| rssi | int | dBm | -45 |
| snr | float | dB | 9.5 |

---

## 🔌 Voltage Conversion (NEW!)

### **What Changed**

**Previously:** Raw ADC values (0-4095)  
**Now:** Actual voltages (V) using your voltage dividers

**Transmitter Code:**
```cpp
// Old (incorrect):
telemetry.voltage_solar = analogRead(PIN_SOLAR);  // Raw ADC (0-4095)
telemetry.voltage_bat = analogRead(PIN_BATTERY);  // Raw ADC

// New (correct):
telemetry.voltage_solar = readVoltageWithDivider(PIN_SOLAR, 2.5);   // 6.23V
telemetry.voltage_bat = readVoltageWithDivider(PIN_BATTERY, 2.0);  // 3.95V
```

**Voltage Divider Function:**
```cpp
float readVoltageWithDivider(int pin, float dividerRatio) {
  // Take 10 samples and average
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(pin);
    delayMicroseconds(100);
  }
  
  // Convert ADC to voltage at GPIO pin
  float adcValue = sum / 10.0;
  float voltageAtPin = (adcValue / 4095.0) * 3.3;
  
  // Apply voltage divider ratio
  // Solar: (15k + 10k) / 10k = 2.5
  // Battery: (10k + 10k) / 10k = 2.0
  float actualVoltage = voltageAtPin * dividerRatio;
  
  return actualVoltage;
}
```

### **Your Voltage Dividers**

**Solar Panel (4× @ 6.5V parallel):**
```
6.5V ──┬── 15kΩ ──┬── GPIO 32
       │          │
      GND       10kΩ
                 │
                GND

Voltage at GPIO = 6.5V × (10k / 25k) = 2.6V ✓
Code converts back: 2.6V × 2.5 = 6.5V ✓
```

**Battery (2× @ 3.7V parallel):**
```
4.2V ──┬── 10kΩ ──┬── GPIO 33
       │          │
      GND       10kΩ
                │
               GND

Voltage at GPIO = 4.2V × (10k / 20k) = 2.1V ✓
Code converts back: 2.1V × 2.0 = 4.2V ✓
```

---

## 📡 LoRA Configuration

**Both transmitter and receiver use same settings:**

```cpp
LoRa.begin(433E6);              // Frequency: 433 MHz
LoRa.setSpreadingFactor(7);     // SF7 (fast data rate)
LoRa.setSignalBandwidth(125E3); // 125 kHz bandwidth
LoRa.setCodingRate4(5);         // 4/5 coding rate
LoRa.setTxPower(20);            // Max power: 20 dBm
LoRa.setSyncWord(0x12);         // Sync word: 0x12
```

**Expected Performance:**
- **Range:** 2-5 km (line of sight)
- **Data rate:** ~5-10 packets/second
- **Packet size:** ~200 bytes (36 CSV values)
- **Transmission interval:** 1 second

---

## 🌐 HTTP API Endpoints

### **Ground Station serves these URLs:**

**1. Main Dashboard**
```
http://192.168.4.1/
```
Returns: Full HTML dashboard with graphs, 3D globe, etc.

**2. Telemetry Data (JSON)**
```
http://192.168.4.1/telemetry
```
Returns:
```json
{
  "timestamp": 45321,
  "packet_id": 1234,
  "accel_x": -0.12,
  "accel_y": 0.08,
  "accel_z": 9.85,
  ...
  "voltage_solar": 6.23,
  "voltage_bat": 3.95,
  ...
  "rssi": -45,
  "snr": 9.5
}
```

**3. Statistics**
```
http://192.168.4.1/stats
```
Returns:
```json
{
  "packets_received": 5234,
  "packets_lost": 12,
  "success_rate": 99.77,
  "uptime_seconds": 3600,
  "rssi_avg": -48,
  "snr_avg": 8.5
}
```

**4. Health Check**
```
http://192.168.4.1/health
```
Returns:
```json
{
  "status": "ok",
  "lora": "connected",
  "last_packet": 1234,
  "age_seconds": 2
}
```

---

## 🔧 Testing Procedure

### **1. Test Transmitter Alone**

```
1. Upload cubesat_transmitter.ino
2. Open Serial Monitor (115200 baud)
3. Watch for:
   ✓ Sensor initialization messages
   ✓ "Transmitting packet #..." every second
   ✓ Voltage readings (solar: 0-6.5V, battery: 3.0-4.2V)
```

**Example Output:**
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
  Temp: 25.3°C | Pressure: 1013.2 hPa
  Solar: 6.23V | Battery: 3.95V (Good)
  RSSI: N/A | Transmission OK
  
Transmitting packet #2
...
```

### **2. Test Receiver Alone**

```
1. Upload groundstation_receiver.ino (different ESP32!)
2. Open Serial Monitor (115200 baud)
3. Watch for:
   ✓ WiFi AP created
   ✓ HTTP server started
   ✓ "Listening for LoRA packets..."
```

**Example Output:**
```
╔═══════════════════════════════════════╗
║   CUBESAT GROUND STATION RECEIVER    ║
╚═══════════════════════════════════════╝

✓ LoRA 433MHz initialized
✓ WiFi AP started: CubeSat_GroundStation
✓ IP Address: 192.168.4.1
✓ HTTP server started on port 80
✓ mDNS responder started: cubesat.local

📡 Listening for LoRA packets...
```

### **3. Test Both Together**

```
1. Power on both ESP32 boards
2. Transmitter should show "Transmission OK"
3. Receiver should show "Packet received #..."
4. Connect to WiFi and open http://192.168.4.1
5. Dashboard should show live data!
```

**Receiver with packets:**
```
📡 Listening for LoRA packets...

📦 Packet #1 received
   RSSI: -45 dBm | SNR: 9.5 dB
   Solar: 6.23V | Battery: 3.95V
   Temp: 25.3°C | GPS: 8 sats
   
📦 Packet #2 received
   RSSI: -46 dBm | SNR: 9.2 dB
   ...
```

---

## 🎯 Troubleshooting

### **No LoRA Communication**

**Check:**
- [ ] Both boards use **same LoRA frequency** (433E6)
- [ ] Both have **same sync word** (0x12)
- [ ] Antennas connected (or distance < 1m for testing)
- [ ] LoRA modules powered (3.3V not 5V!)
- [ ] No metal shielding between boards

**Test:**
```cpp
// Add to receiver loop():
Serial.print("RSSI: ");
Serial.println(LoRa.packetRssi());  // Should show -100 to 0

// If shows 0 constantly = no signal received
```

### **Transmitter Stops After Few Packets**

**Cause:** Sensors crash or GPS timeout

**Fix:**
```cpp
// Add error recovery in transmitter:
if (mpu.getAccX() == 0 && mpu.getAccY() == 0) {
  Serial.println("MPU6050 error, reinitializing...");
  mpu.begin();
}
```

### **Voltage Readings Wrong**

**Check:**
- [ ] Resistor values correct (15kΩ, 10kΩ)
- [ ] Voltage divider wired correctly
- [ ] Solar/battery actually connected
- [ ] Multimeter confirms actual voltage

**Calibrate:**
```cpp
// If multimeter shows 6.15V but code shows 6.23V:
float calibration = 6.15 / 6.23;  // = 0.987
actualVoltage *= calibration;
```

### **Dashboard Shows Old Data**

**Cause:** Packets not updating

**Check receiver serial:**
```
If no "Packet received" messages:
  → LoRA not receiving
If messages but dashboard frozen:
  → HTTP server issue, reboot receiver
```

---

## 📊 Performance Metrics

### **Expected Values**

**LoRA Signal Quality:**
| Distance | RSSI (dBm) | SNR (dB) | Status |
|----------|-----------|----------|--------|
| < 10m | -30 to -50 | 8-12 | Excellent |
| 10-100m | -50 to -80 | 5-10 | Good |
| 100-500m | -80 to -100 | 2-8 | Fair |
| > 500m | -100 to -120 | 0-5 | Poor |

**Power Consumption:**
- **Transmitter:** ~500mA (all sensors + LoRA TX)
- **Receiver:** ~250mA (LoRA RX + WiFi AP)

**Battery Life (4000mAh pack):**
```
Transmitter: 4000mAh / 500mA = 8 hours
With solar (full sun): Indefinite!
```

---

## ✅ Pre-Flight Checklist

**Hardware:**
- [ ] LoRA antennas attached to both boards
- [ ] All sensors connected to transmitter
- [ ] Voltage dividers installed (15kΩ+10kΩ, 10kΩ+10kΩ)
- [ ] Solar panels connected (4× parallel)
- [ ] Battery connected (2× parallel) and charged
- [ ] Common ground on all components

**Software:**
- [ ] Transmitter code uploaded
- [ ] Receiver code uploaded
- [ ] Both boards show successful initialization
- [ ] LoRA communication working (packets received)
- [ ] Dashboard accessible at 192.168.4.1
- [ ] Voltage readings correct (verified with multimeter)

**Testing:**
- [ ] All sensors show reasonable values
- [ ] GPS gets satellite lock (outdoors)
- [ ] Buzzer beeps on flame/high temp
- [ ] Transmission every 1 second
- [ ] RSSI > -100 dBm
- [ ] No packet loss for 1 minute

---

## 🎓 Key Files

```
/sat/firmware/
├── cubesat_transmitter.ino          ← Upload to satellite ESP32
├── groundstation_receiver.ino       ← Upload to ground station ESP32
├── sensor_test_all.ino             ← Test all sensors first!
├── simulator_esp8266.ino           ← Simulator for dashboard testing
├── SENSOR_TEST_GUIDE.md            ← How to test hardware
├── ESP32_UPLOAD_FIX.md             ← Upload troubleshooting
└── LORA_COMMUNICATION_GUIDE.md     ← This file

/sat/dashboard/
├── index.html                      ← Dashboard UI
├── main.js                         ← Dashboard logic
└── style.css                       ← Dashboard styling
```

---

**Your LoRA communication system is ready! Upload both sketches and start receiving telemetry! 📡🛰️**

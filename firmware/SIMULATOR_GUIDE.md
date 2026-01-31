# CubeSat Simulator - Testing Guide

## 🎯 Purpose

This ESP8266 simulator generates **realistic random telemetry data** so you can test both dashboards WITHOUT any real hardware!

**No need for:**
- ❌ LoRA modules
- ❌ Sensors (MPU6050, BMP280, GPS, etc.)
- ❌ Second ESP32 satellite

**Just need:**
- ✅ 1x ESP8266 (NodeMCU, Wemos D1 Mini, etc.)
- ✅ USB cable
- ✅ Computer with WiFi

---

## 📦 Quick Start

### 1. Upload to ESP8266

```bash
# Arduino IDE
1. Open simulator_esp8266.ino
2. Tools → Board → ESP8266 → NodeMCU 1.0 (or your ESP8266 model)
3. Tools → Port → Select your COM port
4. Sketch → Upload
```

### 2. Connect to WiFi

```
SSID: CubeSat_GroundStation
Password: satellite2024
```

### 3. Access Dashboards

**Custom Dashboard:**
```
http://192.168.4.1
```

**NASA OpenMCT:**
Configure plugin to use `http://192.168.4.1/telemetry`

---

## 🔬 What Data is Simulated?

The simulator generates **realistic random values** for all 36 parameters:

### IMU (6 params)
- **Accelerometer:** Small vibrations around gravity (9.81 m/s²)
- **Gyroscope:** Rotation drift ±2°/s

### Environmental (3 params)
- **Temperature:** 20-30°C with slow drift
- **Pressure:** ~1013 hPa ± 5 hPa variations
- **Altitude:** 100-250m with small oscillations

### Light Sensors (5 params)
- **RGB Channels:** Simulated sunlight (25k-35k ADU)
- **TCS34725 Lux:** 10k-20k lux
- **BH1750 Lux:** 1k-15k lux with drift

### Power (2 params)
- **Solar Voltage:** 1.5-3.3V (simulated charging)
- **Battery Voltage:** 3.3-4.2V (realistic Li-ion range)

### GPS (6 params)
- **Position:** Delhi coordinates (28.61°N, 77.21°E) with slow drift
- **Altitude:** Matches BMP280 altitude ± noise
- **Speed:** 0-5 km/h random walk
- **Satellites:** 6-11 visible
- **Lock:** 3D fix (always)

### Air Quality (2 params)
- **MQ135:** 300-600 (safe to moderate)
- **MQ7:** 50-200 ppm

### Safety (2 params)
- **PIR Motion:** 5% random trigger chance
- **Flame:** Always OFF (change to 1 in code to test alerts!)

### Link Quality (2 params)
- **RSSI:** -90 to -50 dBm (varies)
- **SNR:** ~9 dB ± 1 dB

---

## ⚙️ Customization

### Change GPS Location

Edit lines 125-126 in `simulator_esp8266.ino`:

```cpp
float baseLatitude = 28.613900;   // Your latitude
float baseLongitude = 77.209000;  // Your longitude
```

### Test Fire Alert

Change line 180:

```cpp
telemetry.flame_detected = 1;  // Trigger fire alert!
```

### Change Update Rate

Modify line 138:

```cpp
if (millis() - lastUpdate >= 1000) {  // Change 1000 to 500 for 2Hz
```

### Adjust Value Ranges

All ranges are in the `generateTelemetry()` function:

```cpp
// Example: Make temperature hotter
baseTemp = constrain(baseTemp, 30.0, 50.0);  // Changed from 20-30

// Example: More sunlight
telemetry.ambient_light_lux = random(20000, 50000);  // Bright!
```

---

## 🧪 Testing Scenarios

### 1. Normal Flight

Default settings simulate stable flight with:
- Stable altitude drift
- Small vibrations
- Good GPS lock
- Charging battery

### 2. Turbulence

```cpp
// In generateTelemetry():
telemetry.accel_x = randomFloat(-5.0, 5.0);  // Heavy shaking
telemetry.gyro_x = randomFloat(-50.0, 50.0); // Fast rotation
```

### 3. Descent

```cpp
// In generateTelemetry():
baseAltitude -= 1.0;  // Descending 1m/sec
baseAltitude = constrain(baseAltitude, 0.0, 250.0);
```

### 4. Low Battery

```cpp
batteryVolt = 3.3;  // Critical voltage
solarVolt = 0.5;    // Night time (no charging)
```

### 5. GPS Lost

```cpp
telemetry.gps_lock = 0;  // No fix
telemetry.gps_sats = 0;  // No satellites
```

---

## 🖥️ Serial Monitor Output

```
╔═══════════════════════════════════════╗
║   CUBESAT SIMULATOR - ESP8266        ║
║   Realistic Data Generator           ║
╚═══════════════════════════════════════╝

[WiFi] Creating Access Point: CubeSat_GroundStation
[WiFi] AP IP Address: 192.168.4.1
[mDNS] Accessible at: http://cubesat.local
[HTTP] Server started on port 80

╔═══════════════════════════════════════╗
║  TEST DASHBOARDS:                    ║
║  • Custom:  http://192.168.4.1       ║
║  • OpenMCT: Configure to use above   ║
╚═══════════════════════════════════════╝

[SIMULATOR] Generating realistic data...

[SIM #1] Alt: 125.3m | Temp: 25.2°C | Light: 5234 lux | GPS: 8 sats
[SIM #2] Alt: 125.8m | Temp: 25.1°C | Light: 5412 lux | GPS: 9 sats
[SIM #3] Alt: 124.9m | Temp: 25.3°C | Light: 5189 lux | GPS: 8 sats
```

---

## 🔍 Testing Both Dashboards

### Custom Dashboard Test

1. Connect to `CubeSat_GroundStation` WiFi
2. Open `http://192.168.4.1`
3. Verify all widgets update:
   - ✅ Status cards (health, position, power, link)
   - ✅ Ambient Light card updates
   - ✅ Solar/Battery voltage displays
   - ✅ Sensor graphs populate
   - ✅ GPS/Navigation view shows position
   - ✅ Globe shows satellite marker
   - ✅ Diagnostics shows safety status

### NASA OpenMCT Test

1. Start OpenMCT locally: `npm start`
2. Open `http://localhost:8080`
3. Create plots for any telemetry parameter
4. Verify real-time updates (1 Hz)
5. Check all 36 parameters are available

---

## 🆚 Simulator vs Real Hardware

| Feature | Simulator | Real Hardware |
|---------|-----------|---------------|
| **LoRA** | ❌ Not simulated | ✅ 433MHz radio |
| **WiFi AP** | ✅ ESP8266 built-in | ✅ ESP32 built-in |
| **Sensors** | ✅ Realistic random | ✅ Actual readings |
| **GPS** | ✅ Fixed location + drift | ✅ Real position |
| **Data rate** | ✅ 1 Hz | ✅ 1 Hz |
| **JSON format** | ✅ Identical | ✅ Identical |
| **Packet loss** | ❌ 0% (perfect) | ✅ Real RSSI/SNR |
| **Commands** | ❌ Not implemented | ⚠️ Can be added |

**Bottom line:** Simulator is perfect for dashboard/UI testing, but use real hardware for:
- RF range testing
- Actual sensor calibration
- Real-world GPS tracking
- Command & control testing

---

## 🐛 Troubleshooting

### Can't connect to WiFi AP

**Check ESP8266 serial monitor:**
```
[WiFi] AP IP Address: 192.168.4.1
```

**Solution:**
- Restart ESP8266
- Forget WiFi network on laptop and reconnect
- Try IP directly: `http://192.168.4.1`

### Dashboard shows "No data"

**Check browser console (F12):**
```javascript
fetch('http://192.168.4.1/telemetry')
  .then(r => r.json())
  .then(console.log);
```

Should return JSON object.

**Solution:**
- Verify laptop is connected to `CubeSat_GroundStation`
- Check CORS headers in simulator code
- Restart browser

### Serial monitor shows garbage

**Baud rate mismatch:**
- Set to 115200 baud in Arduino IDE

### ESP8266 won't upload

**Common fixes:**
- Press and hold FLASH button during upload
- Disconnect GPIO pins during upload
- Try different USB cable
- Install CH340 drivers (for NodeMCU)

---

## 📊 Performance Stats

**ESP8266 Specifications:**
- **RAM:** ~50KB free (sufficient for JSON)
- **WiFi Clients:** Up to 8 simultaneous
- **HTTP Response Time:** <10ms
- **Update Rate:** 1 Hz (adjustable)
- **Power Consumption:** ~100mA @ 3.3V

**Recommended ESP8266 Boards:**
1. **NodeMCU v3** (easiest to use, USB built-in)
2. **Wemos D1 Mini** (compact, USB built-in)
3. **ESP-12E/F** (requires USB adapter)

---

## 🔀 ESP32 Compatibility

To use ESP32 instead of ESP8266:

1. **Uncomment lines 12-14:**
```cpp
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#define ESP8266WebServer WebServer
```

2. **Comment out lines 9-11:**
```cpp
// #include <ESP8266WiFi.h>
// #include <ESP8266WebServer.h>
// #include <ESP8266mDNS.h>
```

3. **Upload to ESP32**

Everything else works identically!

---

## 💡 Pro Tips

### 1. Keep Simulator Running

Leave simulator powered 24/7 to:
- Demo dashboard remotely
- Develop UI features without hardware
- Test OpenMCT configurations

### 2. Multiple Devices

Connect phone + laptop simultaneously:
- Both can access `http://192.168.4.1`
- Test mobile responsiveness

### 3. Development Workflow

```
1. Code dashboard features using simulator
2. Verify UI updates correctly
3. When ready, test with real hardware
```

### 4. Presentation Mode

For jury demos:
- Start simulator 5 minutes early
- Open all dashboard views
- Set flame_detected = 1 to show safety alerts
- Demonstrate OpenMCT integration

---

## 🚀 Next Steps

1. ✅ Upload simulator to ESP8266
2. ✅ Test custom dashboard
3. ✅ Test NASA OpenMCT
4. ✅ Verify all 36 parameters display
5. ⏭️ When ready, switch to real hardware

**Simulator = Fast iteration for UI development**  
**Real hardware = Final integration testing**

---

**Your dashboard testing is now hardware-independent! 🎉**

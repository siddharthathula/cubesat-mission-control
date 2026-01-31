# How to View CubeSat Data - Dashboard & NASA OpenMCT

## 🎯 Quick Access Guide

**After uploading receiver code, you can access data in 2 ways:**
1. **Custom Dashboard** - Real-time telemetry with gauges and graphs
2. **NASA OpenMCT** - Professional mission control interface

---

## 📡 Step 1: Connect to Ground Station

### **1. Upload Receiver Code**
```bash
Arduino IDE → groundstation_receiver.ino
Board: ESP32 Dev Module
Port: /dev/ttyACM0
Upload Speed: 115200
Click Upload (hold BOOT when "Connecting...")
```

### **2. Wait for WiFi AP to Start**

**Serial Monitor will show:**
```
╔═══════════════════════════════════════╗
║   CUBESAT GROUND STATION RECEIVER    ║
╚═══════════════════════════════════════╝

✓ LoRA 433MHz initialized
✓ WiFi AP started: CubeSat_GroundStation
✓ IP Address: 192.168.4.1
✓ HTTP server started on port 80
✓ mDNS responder started: cubesat.local

╔═══════════════════════════════════════╗
║  DASHBOARDS:                         ║
║  • Custom:  http://192.168.4.1       ║
║  • OpenMCT: http://192.168.4.1/openmct ║
╚═══════════════════════════════════════╝

📡 Listening for LoRA packets...
```

### **3. Connect to WiFi**

**On your phone/laptop:**
```
WiFi Settings
  ↓
Available Networks:
  → CubeSat_GroundStation
  
Password: satellite2026  ← (you changed it!)
```

**Once connected, your device IP will be:** `192.168.4.x`

---

## 🎨 Option 1: Custom Dashboard

### **Access URL:**
```
http://192.168.4.1/
```

**Or:**
```
http://cubesat.local/
```

### **What You'll See:**

```
╔══════════════════════════════════════════════════════════╗
║           CUBESAT TELEMETRY DASHBOARD                    ║
╠══════════════════════════════════════════════════════════╣
║                                                          ║
║  📊 Altitude: 125.4m    🌡️ Temperature: 25.3°C          ║
║  ⚡ Battery: 7.8V       ☀️ Solar: 24.5V                  ║
║  📡 RSSI: -45 dBm       🛰️ GPS: 8 sats (LOCKED)         ║
║                                                          ║
║  [Live Graphs]                                           ║
║  ┌─────────────────────────────────────┐                ║
║  │  Altitude over time                 │                ║
║  │      ╱╲                              │                ║
║  │     ╱  ╲╱                            │                ║
║  └─────────────────────────────────────┘                ║
║                                                          ║
║  [3D Globe with GPS Position]                           ║
║  🌍 Lat: 28.6123, Lon: 77.2345                          ║
║                                                          ║
║  [Gauges]                                                ║
║  Speed: 0 km/h │ Pressure: 1013 hPa │ Motion: OFF       ║
║                                                          ║
╚══════════════════════════════════════════════════════════╝
```

### **Features:**
- ✅ Real-time telemetry updates (every 1 second)
- ✅ Live graphs (altitude, temperature, voltage)
- ✅ 3D rotating globe with GPS marker
- ✅ Color-coded status indicators
- ✅ Battery and solar voltage gauges
- ✅ IMU data (accelerometer, gyroscope)
- ✅ Environmental sensors
- ✅ **Servo control sliders** (if you add the UI from DASHBOARD_SERVO_CONTROL.md)

### **Dashboard Updates Automatically!**

**JavaScript auto-refreshes data:**
```javascript
setInterval(() => {
  fetch('/telemetry')
    .then(r => r.json())
    .then(data => {
      // Updates all displays
      document.getElementById('altitude').textContent = data.altitude;
      document.getElementById('temp').textContent = data.temperature;
      // ... etc
    });
}, 1000);  // Every 1 second
```

---

## 🚀 Option 2: NASA OpenMCT

### **Access URL:**
```
http://192.168.4.1/openmct
```

### **What You'll See:**

**Professional Mission Control Interface:**

```
╔══════════════════════════════════════════════════════════════╗
║  NASA OpenMCT - CubeSat Mission Control                      ║
╠══════════════════════════════════════════════════════════════╣
║  [Tree View]              [Main Display]                     ║
║  ┌──────────────┐         ┌──────────────────────────────┐   ║
║  │ 📁 CubeSat   │         │  Telemetry Plots             │   ║
║  │   ├─ Env    │         │  ┌────────────────────────┐  │   ║
║  │   │  ├─ Temp │         │  │ Temperature vs Time    │  │   ║
║  │   │  ├─ Press│         │  │      ╱──╲              │  │   ║
║  │   │  └─ Alt  │         │  │    ╱    ╲──           │  │   ║
║  │   ├─ Power  │         │  └────────────────────────┘  │   ║
║  │   │  ├─ Solar│         │                              │   ║
║  │   │  └─ Batt │         │  Latest Values:              │   ║
║  │   ├─ GPS    │         │  Altitude: 125.4m            │   ║
║  │   └─ IMU    │         │  Temperature: 25.3°C         │   ║
║  └──────────────┘         │  Battery: 7.8V               │   ║
║                           └──────────────────────────────┘   ║
╚══════════════════════════════════════════════════════════════╝
```

### **Features:**
- ✅ **Hierarchical telemetry tree** (organized by category)
- ✅ **Time-series plots** (zoom, pan, historical data)
- ✅ **Multiple layouts** (create custom views)
- ✅ **Data export** (CSV, JSON)
- ✅ **Limit monitoring** (set alerts for critical values)
- ✅ **Professional UI** (used by real space missions!)

### **Telemetry Categories in OpenMCT:**

**Environmental Sensors:**
- `cubesat.env.temperature` - BMP280 temperature
- `cubesat.env.pressure` - Atmospheric pressure
- `cubesat.env.altitude` - Calculated altitude
- `cubesat.env.ambient_light` - BH1750 lux reading

**Power Management:**
- `cubesat.power.solar_voltage` - Solar panel voltage
- `cubesat.power.battery_voltage` - Battery voltage

**IMU (Motion):**
- `cubesat.imu.accel_x/y/z` - Accelerometer
- `cubesat.imu.gyro_x/y/z` - Gyroscope

**GPS:**
- `cubesat.gps.latitude` - GPS position
- `cubesat.gps.longitude`
- `cubesat.gps.altitude`
- `cubesat.gps.speed`
- `cubesat.gps.satellites`

**Safety:**
- `cubesat.safety.pir_motion` - Motion detector
- `cubesat.safety.flame_detected` - Fire sensor

**Signal Quality:**
- `cubesat.rssi` - LoRA signal strength
- `cubesat.snr` - Signal to noise ratio

---

## 🔧 How to Use Each Dashboard

### **Custom Dashboard - Best For:**
- ✅ Quick glance at all data
- ✅ Live monitoring
- ✅ GPS position visualization
- ✅ **Servo control** (interactive sliders)
- ✅ Mobile-friendly
- ✅ Presentation demos

**Use Case:** "Is the satellite working? What's the current altitude?"

---

### **NASA OpenMCT - Best For:**
- ✅ Detailed analysis
- ✅ Historical data review
- ✅ Multiple plots at once
- ✅ Data export
- ✅ Professional documentation
- ✅ Mission planning

**Use Case:** "How did temperature change over the last 5 minutes? Export the data."

---

## 📊 Data Format from Receiver

### **HTTP Endpoint:**
```
GET http://192.168.4.1/telemetry
```

**Returns JSON:**
```json
{
  "timestamp": 45321,
  "packet_id": 1234,
  "accel_x": -0.12,
  "accel_y": 0.08,
  "accel_z": 9.85,
  "temperature": 25.3,
  "pressure": 1013.2,
  "altitude": 125.4,
  "voltage_solar": 24.5,
  "voltage_bat": 7.8,
  "gps_lat": 28.6123,
  "gps_lon": 77.2345,
  "gps_sats": 8,
  "rssi": -45,
  "snr": 9.5
}
```

**Both dashboards fetch this every 1 second!**

---

## 🎮 Adding Servo Control to Dashboard

**See:** `DASHBOARD_SERVO_CONTROL.md` for complete guide

**Quick Add to Custom Dashboard:**

1. **Open:** Your dashboard HTML file
2. **Add HTML:**
```html
<div class="servo-controls">
  <label>Left Servo: <span id="servoLeftValue">90</span>°</label>
  <input type="range" id="servoLeft" min="0" max="180" value="90"
         oninput="updateServo('left', this.value)">
  
  <label>Right Servo: <span id="servoRightValue">90</span>°</label>
  <input type="range" id="servoRight" min="0" max="180" value="90"
         oninput="updateServo('right', this.value)">
</div>
```

3. **Add JavaScript:**
```javascript
async function updateServo(servo, angle) {
  document.getElementById(`servo${servo.charAt(0).toUpperCase() + servo.slice(1)}Value`).textContent = angle;
  
  await fetch('http://192.168.4.1/servo', {
    method: 'POST',
    headers: {'Content-Type': 'application/json'},
    body: JSON.stringify({servo: servo, angle: parseInt(angle)})
  });
}
```

4. **Move sliders → Servos move in real-time!** 🎮

---

## 🧪 Testing the Dashboards

### **1. Start Ground Station**
```bash
Upload receiver → Wait for WiFi AP
Serial shows: HTTP server started
```

### **2. Connect Computer/Phone**
```
WiFi: CubeSat_GroundStation
Password: satellite2026
```

### **3. Open Both Dashboards**

**Tab 1: Custom Dashboard**
```
http://192.168.4.1/
```

**Tab 2: NASA OpenMCT**
```
http://192.168.4.1/openmct
```

### **4. Start Transmitter**
```bash
Upload transmitter → Powers on
Serial shows: [TX #1] Alt: 125.4m | Temp: 25.3°C
```

### **5. Watch Data Flow!**

**Receiver serial:**
```
📦 Packet #1 received
   RSSI: -45 dBm | SNR: 9.5 dB
   Solar: 24.5V | Battery: 7.8V
```

**Both dashboards update automatically!** 📊

---

## 📱 Mobile Access

**Same URLs work on phone:**
```
1. Connect phone to WiFi: CubeSat_GroundStation
2. Open browser
3. Go to: http://192.168.4.1
4. Dashboard loads!
```

**Custom dashboard is mobile-responsive!** ✅

---

## 🔍 Troubleshooting

### **Dashboard not loading?**
```
✓ Connected to correct WiFi? (CubeSat_GroundStation)
✓ Receiver serial shows "HTTP server started"?
✓ Try: http://192.168.4.1 (not https)
✓ Try: http://cubesat.local
✓ Disable VPN if using one
```

### **Data not updating?**
```
✓ Transmitter powered on?
✓ Receiver serial shows "Packet received"?
✓ LoRA antennas connected?
✓ Distance < 1m for initial test
✓ Press F12 → Console → Check for errors
```

### **OpenMCT not loading?**
```
✓ URL correct? (http://192.168.4.1/openmct)
✓ Note the /openmct at the end
✓ Clear browser cache
✓ Try different browser
```

---

## ✅ Dashboard Comparison

| Feature | Custom Dashboard | NASA OpenMCT |
|---------|-----------------|--------------|
| Real-time data | ✅ Every 1s | ✅ Every 1s |
| Live graphs | ✅ Basic | ✅ Advanced |
| GPS globe | ✅ 3D | ❌ |
| Servo control | ✅ (with mod) | ❌ |
| Historical data | ❌ | ✅ |
| Data export | ❌ | ✅ CSV/JSON |
| Multiple layouts | ❌ | ✅ |
| Mobile friendly | ✅ | ⚠️ OK |
| Ease of use | ✅ Simple | ⚠️ Learning curve |

**TL;DR:**
- **Custom Dashboard:** Quick monitoring + servo control
- **NASA OpenMCT:** Professional analysis + data export

---

## 🎯 Quick Reference

**WiFi:**
- SSID: `CubeSat_GroundStation`
- Password: `satellite2026`

**URLs:**
- Custom: `http://192.168.4.1/`
- OpenMCT: `http://192.168.4.1/openmct`
- Telemetry API: `http://192.168.4.1/telemetry`
- Stats: `http://192.168.4.1/stats`
- Servo Control: `POST http://192.168.4.1/servo`

**Update Rate:** 1 second (both dashboards)

---

**Connect to WiFi and open http://192.168.4.1 to see your CubeSat data! 🚀📡**

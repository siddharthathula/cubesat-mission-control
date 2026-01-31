# CubeSat Data Flow Architecture - Complete Guide

## 📡 Overview: Satellite → Ground Station → Dashboards

```
┌─────────────────────────────────────────────────────────────────────┐
│                    SATELLITE (ESP32 #1)                             │
│  ┌──────────────────────────────────────────────────────────────┐  │
│  │ 12 Sensors → Read Data → Build CSV Packet → LoRA Transmit   │  │
│  └──────────────────────────────────────────────────────────────┘  │
└───────────────────────────────────┬─────────────────────────────────┘
                                    │
                       LoRA 433MHz (CSV String)
                                    ↓
┌─────────────────────────────────────────────────────────────────────┐
│              GROUND STATION (ESP32 #2)                              │
│  ┌──────────────────────────────────────────────────────────────┐  │
│  │ LoRA Receive → Parse CSV → Store → Serve HTTP JSON          │  │
│  └──────────────────────────────────────────────────────────────┘  │
│         WiFi AP: 192.168.4.1 | HTTP Server Port 80                 │
└───────────────┬────────────────────────┬────────────────────────────┘
                │                        │
        GET /telemetry          GET /telemetry
        (JSON Response)         (JSON Response)
                │                        │
                ↓                        ↓
    ┌─────────────────────┐  ┌──────────────────────┐
    │  CUSTOM DASHBOARD   │  │   NASA OpenMCT       │
    │  (Browser Tab #1)   │  │   (Browser Tab #2)   │
    │  HTML/CSS/JS        │  │   Professional UI    │
    │  Real-time Control  │  │   Historical Plots   │
    └─────────────────────┘  └──────────────────────┘
```

---

## 🛰️ SATELLITE → GROUND STATION

### What Satellite SENDS (LoRA Transmission)

**Format:** CSV (Comma-Separated Values)  
**Frequency:** 433 MHz  
**Rate:** 1 packet/second  
**Packet Size:** ~200 characters

**Actual CSV Packet Example:**
```csv
123456,42,0.12,-0.05,9.81,0.5,-0.3,0.1,25.4,1013.2,120.5,450,120,32000,28000,25000,15000,4523.5,2048,3200,28.6139,77.2090,250.0,0.5,8,2,0,1
```

**CSV Field Breakdown:**
```
Field  Value       Parameter Name          Description
────────────────────────────────────────────────────────────────
0      123456      timestamp               Milliseconds since boot
1      42          packet_id               Sequential counter
2      0.12        accel_x                 Acceleration X (m/s²)
3      -0.05       accel_y                 Acceleration Y
4      9.81        accel_z                 Acceleration Z
5      0.5         gyro_x                  Gyroscope X (°/s)
6      -0.3        gyro_y                  Gyroscope Y
7      0.1         gyro_z                  Gyroscope Z
8      25.4        temperature             Temperature (°C)
9      1013.2      pressure                Pressure (hPa)
10     120.5       altitude                Altitude (m)
11     450         mq135_air_quality       Air quality (ADC)
12     120         mq7_co                  CO level (ADC)
13     32000       color_r                 Red channel
14     28000       color_g                 Green channel
15     25000       color_b                 Blue channel
16     15000       light_lux               TCS34725 light
17     4523.5      ambient_light_lux       BH1750 light (NEW!)
18     2048        voltage_solar           Solar ADC (0-4095)
19     3200        voltage_bat             Battery ADC (0-4095)
20     28.6139     gps_lat                 Latitude (decimal)
21     77.2090     gps_lon                 Longitude (decimal)
22     250.0       gps_alt                 GPS altitude (m)
23     0.5         gps_speed               Ground speed (km/h)
24     8           gps_sats                Satellites tracked
25     2           gps_lock                Fix type (0/1/2)
26     0           pir_motion              Thermal bio-scanner
27     1           flame_detected          Flame sensor
```

**Transmitted via LoRA every 1 second**

---

## 📡 GROUND STATION → DASHBOARDS

### What Ground Station RECEIVES

**Input:** LoRA radio packet (CSV string)  
**Additional Data:** RSSI and SNR from LoRA module

### Ground Station Processing Pipeline

```cpp
// Step 1: Receive LoRA packet
LoRa.parsePacket() → "123456,42,0.12,-0.05,9.81,..."

// Step 2: Extract signal quality
rssi = LoRa.packetRssi()  // e.g., -65 dBm
snr = LoRa.packetSnr()    // e.g., 9.5 dB

// Step 3: Parse CSV into struct
parseCSV(packet) → telemetry.accel_x = 0.12
                   telemetry.temperature = 25.4
                   ...
                   
// Step 4: Add reception metadata
telemetry.rssi = -65
telemetry.snr = 9.5
telemetry.last_update = millis()

// Step 5: Wait for HTTP request...
```

### What Ground Station SENDS (HTTP Response)

**Endpoint:** `http://192.168.4.1/telemetry`  
**Method:** GET  
**Format:** JSON  
**Rate:** On-demand (polled by dashboards)

**Actual JSON Response:**
```json
{
  "timestamp": 123456,
  "packet_id": 42,
  "accel_x": 0.12,
  "accel_y": -0.05,
  "accel_z": 9.81,
  "gyro_x": 0.5,
  "gyro_y": -0.3,
  "gyro_z": 0.1,
  "temperature": 25.4,
  "pressure": 1013.2,
  "altitude": 120.5,
  "mq135_air_quality": 450,
  "mq7_co": 120,
  "color_r": 32000,
  "color_g": 28000,
  "color_b": 25000,
  "light_lux": 15000,
  "ambient_light_lux": 4523.5,
  "voltage_solar": 2.08,
  "voltage_bat": 3.18,
  "gps_lat": 28.613900,
  "gps_lon": 77.209000,
  "gps_alt": 250.0,
  "gps_speed": 0.5,
  "gps_sats": 8,
  "gps_lock": 2,
  "pir_motion": 0,
  "flame_detected": 1,
  "rssi": -65,
  "snr": 9.5,
  "openmct_timestamp": 1706634000000
}
```

**Note:** Ground station converts ADC values to voltages:
- `voltage_solar = (2048 * 3.3) / 4095 = 2.08V`
- `voltage_bat = (3200 * 3.3) / 4095 = 3.18V`

---

## 💻 BACKEND: ESP32 HTTP Server

### Architecture

```cpp
// Web Server running on ESP32
WebServer server(80);

// Routes defined:
server.on("/telemetry", HTTP_GET, handleTelemetry);  // Main data endpoint
server.on("/stats", HTTP_GET, handleStats);          // Session statistics
server.on("/health", HTTP_GET, handleHealth);        // System status
server.on("/", HTTP_GET, handleRoot);                // Landing page
```

### Backend Request Flow

```
1. Dashboard makes request: fetch('http://192.168.4.1/telemetry')
                           ↓
2. ESP32 HTTP server receives GET request
                           ↓
3. Server runs handleTelemetry() function
                           ↓
4. Function builds JSON from latest telemetry struct
                           ↓
5. Server sends response with CORS headers:
   - Access-Control-Allow-Origin: *
   - Content-Type: application/json
                           ↓
6. Dashboard receives JSON and updates UI
```

### Backend Code (Simplified)

```cpp
void handleTelemetry() {
  // Add CORS for browser access
  server.sendHeader("Access-Control-Allow-Origin", "*");
  
  // Build JSON document
  StaticJsonDocument<1024> doc;
  doc["temperature"] = telemetry.temperature;
  doc["altitude"] = telemetry.altitude;
  doc["ambient_light_lux"] = telemetry.ambient_light_lux;
  // ... (all 36 fields)
  
  // Serialize to string and send
  String response;
  serializeJson(doc, response);
  server.send(200, "application/json", response);
}
```

### Statistics Endpoint

```
GET /stats → Returns session metrics:
{
  "packets_received": 1234,
  "packets_lost": 12,
  "session_duration": 3600,
  "packet_rate": 0.95,
  "loss_rate": 0.97
}
```

---

## 🎨 FRONTEND: Custom Dashboard

### Dashboard Request Cycle

```javascript
// Polling loop (every 200ms)
setInterval(fetchTelemetry, 200);

async function fetchTelemetry() {
  // 1. HTTP GET request
  const response = await fetch('http://192.168.4.1/telemetry');
  
  // 2. Parse JSON
  const data = await response.json();
  
  // 3. Update UI elements
  document.getElementById('temperature').innerText = data.temperature + '°C';
  document.getElementById('ambientLight').innerText = data.ambient_light_lux + ' lux';
  
  // 4. Update charts
  tempChart.data.labels.push(new Date());
  tempChart.data.datasets[0].data.push(data.temperature);
  tempChart.update();
  
  // 5. Update 3D globe position
  world.pointsData([{
    lat: data.gps_lat,
    lng: data.gps_lon,
    alt: data.gps_alt / 100000
  }]);
}
```

### UI Update Mapping

```javascript
// Raw JSON → Dashboard Display

data.ambient_light_lux (4523.5) → "4523.5 lux" (Ambient Light card)
data.temperature (25.4)         → "25.4°C" (Temperature gauge)
data.altitude (120.5)           → "120.5 m" (Altitude indicator)
data.gps_lat (28.6139)          → "28.613900°" (GPS Latitude field)
data.rssi (-65)                 → "RSSI: -65 dBm" (Link quality)
data.flame_detected (1)         → Activates red alert + buzzer icon
data.accel_x (0.12)             → New point on Accelerometer X chart
```

### Chart Updates

```javascript
// Chart.js integration
const accelChart = new Chart(ctx, {
  type: 'line',
  data: {
    datasets: [{
      label: 'Accel X',
      data: [] // Populated from data.accel_x
    }]
  }
});

// Add new data point
accelChart.data.datasets[0].data.push(data.accel_x);
accelChart.update();
```

---

## 🚀 FRONTEND: NASA OpenMCT

### OpenMCT Request Cycle

```javascript
// OpenMCT Plugin (cubesat-plugin.js)

subscribe: function(domainObject, callback) {
  var endpoint = 'http://192.168.4.1/telemetry';
  
  var interval = setInterval(function() {
    // 1. Fetch telemetry
    fetch(endpoint)
      .then(response => response.json())
      .then(function(data) {
        // 2. Add timestamp for OpenMCT
        data.timestamp = Date.now();
        
        // 3. Send to OpenMCT
        callback(data);  // OpenMCT handles plotting
      });
  }, 1000);  // Poll every 1 second
}
```

### OpenMCT Data Flow

```
1. User creates plot: "BH1750 Ambient Light"
                     ↓
2. OpenMCT subscribes to telemetry source
                     ↓
3. Plugin fetches http://192.168.4.1/telemetry every 1s
                     ↓
4. Plugin extracts: data.ambient_light_lux = 4523.5
                     ↓
5. Plugin calls: callback({ timestamp: Date.now(), ambient_light_lux: 4523.5 })
                     ↓
6. OpenMCT adds point to plot at current time
                     ↓
7. Plot auto-scales and scrolls
```

---

## 🔄 Complete Data Journey Example

### From Sensor Reading to Dashboard Display

```
┌─ SATELLITE (t=0ms) ─────────────────────────────────────────┐
│ BH1750 sensor detects light → lightMeter.readLightLevel()   │
│ Returns: 4523.5 lux                                         │
│                                                             │
│ Build CSV: "...,4523.5,..."                                │
│ LoRA transmit at 433MHz                                     │
└─────────────────────────┬───────────────────────────────────┘
                          │ (Radio waves, ~5-10ms)
┌─ GROUND STATION (t=10ms) ───────────────────────────────────┐
│ LoRA receives packet                                        │
│ parseCSV() → telemetry.ambient_light_lux = 4523.5          │
│ Add RSSI = -65 dBm, SNR = 9.5 dB                           │
│ Store in memory, wait for HTTP request...                  │
└─────────────────────────┬───────────────────────────────────┘
                          │ (WiFi network, ~2ms)
┌─ DASHBOARD (t=212ms) ───────────────────────────────────────┐
│ JavaScript: fetch('http://192.168.4.1/telemetry')          │
│ Receive: { ..., "ambient_light_lux": 4523.5, ... }        │
│                                                             │
│ Update UI:                                                  │
│   document.getElementById('ambientLight').innerText        │
│     = '4523.5 lux'                                         │
│                                                             │
│ User sees: ☀️ Ambient Light: 4523.5 lux                    │
└─────────────────────────────────────────────────────────────┘

Total latency: ~212ms (sensor → display)
```

---

## 📊 Data Rate & Performance

### Transmission Metrics

| Metric | Value | Notes |
|--------|-------|-------|
| LoRA packet rate | 1/second | Configurable in firmware |
| CSV packet size | ~200 bytes | 28 comma-separated fields |
| LoRA bandwidth | 125 kHz | SF7, coding rate 4/5 |
| LoRA range | 1-3 km | Line of sight, 20dBm TX power |
| Dashboard poll rate | 5/second | 200ms interval |
| OpenMCT poll rate | 1/second | 1000ms interval |
| HTTP response time | <5ms | ESP32 local server |
| Total sensor-to-UI latency | <250ms | Satellite → Dashboard |

### Data Volume

**Per packet:**
- LoRA transmission: 200 bytes
- JSON response: ~800 bytes

**Per hour:**
- LoRA: 720 KB (3600 packets × 200 bytes)
- HTTP: Depends on client requests (~14.4 MB if polled 5×/sec)

---

## 🔧 Control Flow (Dashboard → Satellite)

### Future Enhancement: Commands

Currently **one-way (satellite → ground)**. For bidirectional:

```
┌─ DASHBOARD ────────────────────────────────────────────────┐
│ User clicks: "Activate Thruster Left"                      │
└─────────────────┬──────────────────────────────────────────┘
                  ↓
┌─ GROUND STATION ───────────────────────────────────────────┐
│ POST /command { "action": "thruster_left_on" }            │
│ Store command in queue                                     │
└─────────────────┬──────────────────────────────────────────┘
                  ↓ (LoRA 433MHz)
┌─ SATELLITE ────────────────────────────────────────────────┐
│ Receive command packet                                     │
│ Execute: digitalWrite(THRUSTER_LEFT, HIGH)                │
└─────────────────────────────────────────────────────────────┘
```

*(Not implemented yet - for future version)*

---

## 🎯 Summary Table

| Component | Input | Processing | Output |
|-----------|-------|------------|--------|
| **Satellite** | 12 sensor readings | Build CSV packet | LoRA transmission (200 bytes) |
| **LoRA Link** | Radio waves 433MHz | Air propagation | Received packet + RSSI/SNR |
| **Ground Station** | LoRA CSV + signal quality | Parse CSV → JSON + HTTP server | JSON via WiFi |
| **Custom Dashboard** | HTTP GET /telemetry | Parse JSON → Update DOM | Real-time UI display |
| **NASA OpenMCT** | HTTP GET /telemetry | Parse JSON → Plot data | Professional graphs |

---

## 🔍 Debugging: How to Monitor Data Flow

### 1. Satellite Serial Monitor
```bash
# Arduino IDE → Serial Monitor (115200 baud)
[TX #42] Alt: 120.5m | Temp: 25.4°C | GPS: 8 sats | Solar: 2.08V
```

### 2. Ground Station Serial Monitor
```bash
[RX #42] RSSI: -65 dBm | SNR: 9.5 dB | Alt: 120.5m | Temp: 25.4°C
```

### 3. Browser Console
```javascript
// Chrome DevTools → Console
fetch('http://192.168.4.1/telemetry')
  .then(r => r.json())
  .then(d => console.log(d));

// Output:
// { timestamp: 123456, ambient_light_lux: 4523.5, ... }
```

### 4. cURL Command
```bash
curl http://192.168.4.1/telemetry | jq .
```

---

**Your CubeSat system is a complete IoT pipeline!** 🚀

Satellite sensors → LoRA radio → HTTP server → Web dashboards

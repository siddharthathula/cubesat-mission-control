# Complete Dashboard Testing Guide - ESP8266 Simulator

## 🎯 Goal: Test Both Dashboards Without Hardware

You have **2 dashboards** that need testing:
1. **Custom Dashboard** (`/Desktop/Antigravity/sat/custom_dashboard/`)
2. **NASA OpenMCT** (`~/openmct/`)

Both will pull data from the **ESP8266 simulator** via WiFi!

---

## 📋 Complete Testing Workflow

```
ESP8266 Simulator (generates fake data)
         ↓ WiFi AP: CubeSat_GroundStation
         ↓ Serves: http://192.168.4.1/telemetry
         ↓
    ┌────┴────┐
    ↓         ↓
Custom      NASA
Dashboard   OpenMCT
```

---

## 🚀 PART 1: Setup ESP8266 Simulator

### Step 1: Upload Simulator Firmware

```bash
# Open Arduino IDE
# File → Open → simulator_esp8266.ino
# Location: /home/siddhartha/Desktop/Antigravity/sat/firmware/simulator_esp8266.ino
```

**Arduino IDE Settings:**
- Board: `ESP8266 → NodeMCU 1.0` (or your ESP8266 board)
- Port: `/dev/ttyUSB0` (or your port)
- Upload Speed: `115200`

**Click Upload** ⚡

### Step 2: Verify Simulator is Running

Open Serial Monitor (115200 baud):

```
╔═══════════════════════════════════════╗
║   CUBESAT SIMULATOR - ESP8266        ║
║   Realistic Data Generator           ║
╚═══════════════════════════════════════╝

[WiFi] Creating Access Point: CubeSat_GroundStation
[WiFi] AP IP Address: 192.168.4.1
[HTTP] Server started on port 80

[SIM #1] Alt: 125.3m | Temp: 25.2°C | Light: 5234 lux | GPS: 8 sats
```

**✅ If you see this:** Simulator is working!

### Step 3: Connect to WiFi

**On your laptop:**
```
WiFi Settings → Available Networks:
- CubeSat_GroundStation
  Password: satellite2024
```

**Connect!**

### Step 4: Test Data Endpoint

**Open browser and go to:**
```
http://192.168.4.1/telemetry
```

**You should see JSON:**
```json
{
  "timestamp": 123456,
  "temperature": 25.4,
  "altitude": 125.3,
  "ambient_light_lux": 5234.5,
  "gps_lat": 28.613900,
  ...
}
```

**✅ If you see JSON:** Ready to test dashboards!

---

## 🎨 PART 2: Test Custom Dashboard

### Method A: Open HTML File Directly

**Easy way - just open in browser:**

```bash
# Navigate to dashboard folder
cd ~/Desktop/Antigravity/sat/custom_dashboard/

# Right-click index.html → Open With → Firefox/Chrome
# Or from terminal:
firefox index.html
# or
google-chrome index.html
```

**⚠️ Important:** Make sure you're connected to `CubeSat_GroundStation` WiFi first!

### Method B: Serve Via HTTP (Better)

```bash
cd ~/Desktop/Antigravity/sat/custom_dashboard/

# Serve with Python
python3 -m http.server 8000

# Open browser:
http://localhost:8000
```

### Expected Result - Custom Dashboard

**You should see:**

✅ **Overview Section:**
- System Health: ~95%
- Position: 28.61°, 77.21°
- Power Status: ~3.7V
- **Ambient Light: 5234 lux** (updating!)
- Solar Power: ~2.5V (varying)
- Battery: ~3.7V (varying)
- Link Quality: Good

✅ **Graphs Section:**
- Accelerometer graph populating
- Temperature graph climbing
- Gyroscope showing movement

✅ **GPS/Navigation:**
- Map showing Delhi location
- Satellite count: 8-11

✅ **Globe View:**
- 3D Earth rotating
- Satellite marker at Delhi coordinates

**All values should update every ~200ms!**

---

## 🛰️ PART 3: Test NASA OpenMCT

### Fix OpenMCT Black Screen First

**Edit:** `/home/siddhartha/openmct/index.html`

**Around line 227-234, change from:**
```javascript
openmct.install(CubeSatPlugin());

document.addEventListener('DOMContentLoaded', function () {
  openmct.start();
});
```

**To this (safer version):**
```javascript
document.addEventListener('DOMContentLoaded', function () {
  // Install CubeSat plugin after DOM ready
  if (typeof CubeSatPlugin === 'function') {
    console.log('✓ Loading CubeSat plugin...');
    try {
      openmct.install(CubeSatPlugin());
      console.log('✓ CubeSat plugin installed!');
    } catch(e) {
      console.error('✗ Plugin error:', e);
    }
  } else {
    console.warn('⚠ CubeSat plugin not found - skipping');
  }
  
  openmct.start();
  console.log('✓ OpenMCT started');
});
```

**Save and continue...**

### Start OpenMCT Server

```bash
cd ~/openmct
npm start
```

**Wait for:**
```
webpack compiled successfully
```

### Open OpenMCT

**Browser:** `http://localhost:8080`

**✅ You should see:**
- NASA OpenMCT interface (not black!)
- Left sidebar with folders
- **"CubeSat Project"** folder
- Inside: **"CubeSat Telemetry"** object

### Create Your First Plot

1. **Click** "CubeSat Telemetry" in left sidebar
2. **Click** "Create" button (top-right)
3. **Select** "Plot"
4. Name it: "Temperature Monitor"
5. **Click** "+ Add Telemetry"
6. **Select** "Temperature"
7. **Watch the plot populate!**

### Create More Visualizations

**Recommended plots:**

**Environmental Dashboard:**
```
1. Temperature (line plot)
2. Pressure (line plot)
3. Altitude (line plot)
```

**Power Monitor:**
```
1. Solar Panel Voltage
2. Battery Voltage
```

**Motion Analysis:**
```
1. Accel X/Y/Z (overlay plot)
2. Gyro X/Y/Z (overlay plot)
```

**Light Sensors:**
```
1. BH1750 Ambient Light (your new sensor!)
2. TCS34725 Light
```

**All 36 parameters available!**

---

## 🔄 Side-by-Side Testing

**Best approach:** Use both dashboards simultaneously!

### Setup:

**Terminal 1:**
```bash
# ESP8266 Serial Monitor (Arduino IDE)
# Watch simulated data being generated
```

**Terminal 2:**
```bash
cd ~/Desktop/Antigravity/sat/custom_dashboard/
python3 -m http.server 8000
```

**Terminal 3:**
```bash
cd ~/openmct
npm start
```

**Browser Tabs:**
1. **Tab 1:** `http://192.168.4.1` - Simulator status page
2. **Tab 2:** `http://localhost:8000` - Custom Dashboard
3. **Tab 3:** `http://localhost:8080` - NASA OpenMCT

**All pulling from the same simulated data!** 🎯

---

## 📊 What to Look For (Testing Checklist)

### Custom Dashboard Test:
- [ ] All status cards show values (not "-- ")
- [ ] Ambient Light updates (1000-15000 lux range)
- [ ] Solar voltage varies (1.5-3.3V)
- [ ] Battery voltage drifts (3.3-4.2V)
- [ ] Temperature changes slowly (20-30°C)
- [ ] Altitude oscillates (100-250m)
- [ ] GPS shows Delhi coordinates
- [ ] Globe shows satellite marker
- [ ] Graphs are populating
- [ ] No console errors (F12)

### NASA OpenMCT Test:
- [ ] Page loads (not black screen)
- [ ] "CubeSat Project" folder visible
- [ ] Can create plots
- [ ] Plots show data updating
- [ ] All 36 parameters available
- [ ] Real-time mode works
- [ ] Can export data to CSV

---

## 🐛 Troubleshooting

### Custom Dashboard Shows "No Data"

**Check:**
```bash
# 1. Are you connected to CubeSat_GroundStation WiFi?
iwconfig | grep ESSID

# 2. Can you reach simulator?
ping 192.168.4.1

# 3. Does /telemetry work?
curl http://192.168.4.1/telemetry
```

**Browser Console (F12):**
```javascript
// Check if fetching works
fetch('http://192.168.4.1/telemetry')
  .then(r => r.json())
  .then(console.log);
```

### OpenMCT Still Black

**Follow these steps:**

1. **Open browser console (F12)**
2. **Look for red errors**
3. **Common fixes:**

**If:** `CubeSatPlugin is not defined`
```bash
# Check file exists
ls ~/openmct/cubesat-plugin.js

# Verify it's loaded in index.html line ~31:
grep "cubesat-plugin" ~/openmct/index.html
```

**If:** `CORS error` or `Failed to fetch`
- This is OK! Just means ESP32 not connected yet
- OpenMCT should still load, just no data

**If:** Any other JavaScript error
- Comment out the plugin temporarily
- Test OpenMCT works without it
- Then debug plugin separately

### Simulator Not Generating Data

**Serial Monitor shows:**
```
[SIMULATOR] Generating realistic data...

(but no [SIM #X] messages)
```

**Fix:** Check loop() function or restart ESP8266

---

## 🎬 Demo Flow for Testing

**Perfect testing sequence:**

1. **Power ESP8266** (simulator starts)
2. **Wait 10 seconds** (WiFi AP starts)
3. **Connect laptop** to CubeSat_GroundStation
4. **Open simulator page:** `http://192.168.4.1`
   - Verify packet count increasing
5. **Open custom dashboard:** `http://localhost:8000`
   - Watch all widgets update
   - Check Ambient Light card
6. **Open NASA OpenMCT:** `http://localhost:8080`
   - Create temperature plot
   - Watch real-time graph
7. **Take screenshots** for presentation! 📸

---

## 💡 Pro Tips

### Make Simulator More Interesting

**Edit simulator_esp8266.ino:**

```cpp
// Line 180 - Trigger fire alert
telemetry.flame_detected = 1;  // Test buzzer alerts!

// Line 188 - Make it hotter
baseTemp = constrain(baseTemp, 35.0, 50.0);  // Summer mode

// Lines 226-227 - Faster movement
latDrift += randomFloat(-0.001, 0.001);  // Satellite moving!
lonDrift += randomFloat(-0.001, 0.001);
```

**Re-upload and watch dashboards react!**

### Record Screenshots for Presentation

```bash
# Screenshot tool
gnome-screenshot -w  # Window screenshot
gnome-screenshot -a  # Area screenshot
```

**Capture:**
- Custom dashboard Overview
- Custom dashboard 3D Globe
- OpenMCT with multiple plots
- Simulator status page

### Test Different Scenarios

**Scenario 1: Normal Flight**
- Default simulator settings
- Stable altitude, good GPS

**Scenario 2: Emergency**
- Set `flame_detected = 1`
- Watch dashboard alerts

**Scenario 3: Power Low**
- Reduce battery voltage
- Test power warnings

---

## ✅ Success Criteria

**You know it's working when:**

✅ ESP8266 serial shows packets generating  
✅ Custom dashboard real-time updates  
✅ Ambient Light widget changes  
✅ Globe shows moving satellite  
✅ OpenMCT plots populate  
✅ All 36 parameters accessible  
✅ No console errors  
✅ Both dashboards update simultaneously

---

## 📸 What to Demo for Jury

**Show this sequence:**

1. **ESP8266 Serial Monitor**
   - "Look, simulated telemetry generating"
   
2. **Custom Dashboard**
   - "12 sensors, real-time 3D visualization"
   - **Point out BH1750 Ambient Light**
   
3. **NASA OpenMCT**
   - "Industry-standard mission control software"
   - "All 36 parameters, historical plots"

4. **Side-by-side comparison**
   - "Both pulling from same data source"
   - "Professional aerospace workflow"

**Jury will be impressed!** 🏆

---

**Start with Step 1: Upload simulator_esp8266.ino** 🚀

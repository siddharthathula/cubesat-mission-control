# 🎯 **Full CubeSat Dashboard - Quick Access**

## **Your Comprehensive Mission Control Dashboard**

**Location:** `/home/siddhartha/Desktop/Antigravity/sat/custom_dashboard/`

![Dashboard](file:///home/siddhartha/.gemini/antigravity/brain/ad1524a7-7043-45e7-a4cf-61303db4b75c/cubesat_main_dashboard_overview_1769818375395.png)

---

## **✅ Updated Configuration**

Dashboard is now configured with your current system:
- ✅ **ESP32-CAM:** `10.112.78.75` (live video)
- ✅ **Ground Station:** `10.112.78.40` (telemetry data)
- ✅ **All features ready**

---

## **🚀 How to Start the Dashboard**

### **Step 1: Open New Terminal**
Press `Ctrl+Alt+T`

### **Step 2: Start Web Server**
```bash
cd /home/siddhartha/Desktop/Antigravity/sat/custom_dashboard
python3 -m http.server 8000
```

**You'll see:**
```
Serving HTTP on 0.0.0.0 port 8000 (http://0.0.0.0:8000/) ...
```

### **Step 3: Open in Browser**
```
http://localhost:8000/
```

---

## **📊 Dashboard Features**

### **Overview Tab** (Default)
- **System Health** - 95% operational status
- **ESP32-CAM Live Feed** - Real-time video stream
- **3D Attitude Cube** - Pitch, Roll, Yaw visualization  
- **Environmental Sensors** - Temperature, Pressure
- **Signal Quality** - RSSI, Link status

### **Sensor Graphs Tab**
- **Accelerometer** - X, Y, Z axes real-time plot
- **Gyroscope** - Angular velocity charts
- **RGB Spectrum** - Color sensor visualization
- **Environmental** - Temperature & Pressure trending

### **Propulsion Control Tab**
- **Servo Controls** - Left/Right angle sliders (0-180°)
- **Thrust Vector** - Interactive control panel
- **Command Sending** - Direct servo commands to CubeSat

### **GPS/Navigation Tab**
- **Map View** - Live position tracking
- **Coordinates** - Lat/Lon display
- **Speed & Altitude** - Real-time metrics
- **Satellite Count** - GPS lock status

### **Telemetry Tab**
- **All Sensor Data** - Complete telemetry table
- **Real-time Updates** - 1-second refresh
- **36 Parameters** - Every sensor reading

### **Data Export Tab**
- **CSV Export** - Download collected data
- **Session Reports** - Statistics summary

---

## **🎬 Quick Demo**

**1. Start Dashboard:**
```bash
cd /home/siddhartha/Desktop/Antigravity/sat/custom_dashboard
python3 -m http.server 8000
```

**2. Open browser:** `http://localhost:8000/`

**3. You'll see:**
- Live camera feed from ESP32-CAM
- Real-time telemetry graphs updating
- 3D attitude cube rotating with real data
- All sensor readings in sidebar

**4. Click tabs to explore:**
- `Sensor Graphs` → See live charts
- `Propulsion Control` → Test servo sliders
- `GPS/Navigation` → View location map

---

## **💡 Pro Tips**

### **Side-by-Side Setup:**
- **Tab 1:** Camera only - `http://10.112.78.75/`
- **Tab 2:** Dashboard - `http://localhost:8000/`
- **Tab 3:** OpenMCT - `http://localhost:8080/`

### **Servo Control:**
1. Go to "Propulsion Control" tab
2. Adjust left/right servo sliders
3. Click "Send Command"
4. Command sent via LoRA to CubeSat!

### **Data Export:**
1. Go to "Data Export" tab
2. Click "Export CSV"
3. Download full telemetry log

### **Full Screen Camera:**
- Click camera feed to maximize
- ESC to exit full screen

---

## **❓ Troubleshooting**

### **No Video Feed?**
Check ESP32-CAM is accessible:
```
http://10.112.78.75/
```
If you see video there, dashboard should work too.

### **No Telemetry Data?**
Verify ground station endpoint:
```
http://10.112.78.40/telemetry
```
Should return JSON with sensor data.

### **Port 8000 in use?**
Use a different port:
```bash
python3 -m http.server 9000
# Then open: http://localhost:9000/
```

### **Servo Controls Not Working?**
Make sure:
1. CubeSat transmitter is powered on
2. LoRA connection established
3. Serial monitor shows packet reception

---

## **📱 Access from Phone/Tablet**

**Find your computer's IP:**
```bash
hostname -I
```

Example output: `10.112.78.50`

**Then on phone/tablet:**
```
http://10.112.78.50:8000/
```

Dashboard works on mobile too! 📱

---

## **✅ Summary**

**Your Full Dashboard has:**
- ✅ Live ESP32-CAM video feed
- ✅ Real-time sensor graphs
- ✅ 3D attitude visualization
- ✅ Interactive servo controls
- ✅ GPS map tracking
- ✅ Complete telemetry display
- ✅ Data export capability

**To use:**
```bash
cd /home/siddhartha/Desktop/Antigravity/sat/custom_dashboard
python3 -m http.server 8000
```

Open: `http://localhost:8000/`

**🚀 Your mission control is ready!**

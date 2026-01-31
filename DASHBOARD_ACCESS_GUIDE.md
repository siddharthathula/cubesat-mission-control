# 📊 Dashboard Access Guide

## **Quick Links**

### 🖥️ **Ground Station Web Dashboard**
```
http://10.112.78.40/
```
**What you'll see:**
- System status (WiFi, LoRA connected)
- Quick navigation to telemetry endpoints
- Real-time system health

**Live Telemetry (JSON format):**
```
http://10.112.78.40/telemetry
```

**Other Endpoints:**
```
http://10.112.78.40/stats   → Packet statistics
http://10.112.78.40/health  → System health check
```

---

### 🎥 **ESP32-CAM (Live Video)**
```
http://10.112.78.75/
```

---

## 🚀 **NASA OpenMCT (Professional Dashboard)**

### **Step 1: Start OpenMCT Server**

Open a **new terminal** and run:

```bash
cd /home/siddhartha/openmct
npm start
```

**Wait for:**
```
Webpack compiled successfully!
Server listening on port 8080
```

### **Step 2: Open in Browser**

```
http://localhost:8080
```

### **Step 3: Find CubeSat Data**

1. Look for **"CubeSat Project"** folder in left sidebar
2. Click to expand
3. You'll see **"CubeSat Telemetry"** with all 36 sensor parameters

### **Step 4: Create Visualizations**

**Method 1: Drag and Drop**
- Drag "CubeSat Telemetry" to the workspace
- It will create a table with all live data

**Method 2: Create Custom Plot**
1. Right-click "CubeSat Telemetry"
2. Choose **"Create" → "Plot"**
3. Click **"+ Add Telemetry"**
4. Select parameters (e.g., Temperature, Altitude, Accel X)
5. Watch real-time graphs!

**Method 3: Create LAD Table** (Latest values)
1. Right-click "CubeSat Telemetry"
2. Choose **"Create" → "LAD Table"**
3. Shows latest value for each sensor

---

## 📈 **Example Dashboards**

### **Temperature & Altitude**
1. Create Plot
2. Add: Temperature, Pressure, Altitude
3. See environmental changes in real-time

### **Accelerometer (3-axis)**
1. Create Plot
2. Add: Accel X, Accel Y, Accel Z
3. Monitor attitude and vibration

### **Power Monitoring**
1. Create Plot  
2. Add: Solar Voltage, Battery Voltage
3. Track power generation and consumption

### **GPS Tracking**
1. Create LAD Table
2. Add: GPS Lat, GPS Lon, GPS Speed, GPS Sats
3. Monitor position and satellite lock

---

## 💡 **Pro Tips**

### **Real-time Mode**
- Bottom-left: Click clock icon
- Select **"Realtime"**
- Choose time window (1 min, 5 min, 30 min)

### **Save Your Layout**
- OpenMCT automatically saves your workspace
- Your plots and arrangements persist across sessions

### **Multiple Plots**
- Create different plots for different sensor groups
- Arrange side-by-side for comprehensive monitoring

### **Export Data**
- Right-click any plot → **Export** → CSV
- Download telemetry history for analysis

---

## 🎯 **Quick Test**

### **Verify Telemetry is Working:**

1. **Open telemetry endpoint in browser:**
   ```
   http://10.112.78.40/telemetry
   ```

2. **You should see JSON like:**
   ```json
   {
     "timestamp": 12345,
     "packet_id": 1,
     "temperature": 25.4,
     "altitude": 123.5,
     "accel_x": 0.01,
     ...
   }
   ```

3. **If you see data:**
   - ✅ Ground station is receiving
   - ✅ OpenMCT will display it automatically

4. **If no data yet:**
   - ⚠️ Turn on CubeSat transmitter
   - Watch serial monitor for: `[RX #1] RSSI: ...`

---

## 🔄 **Multi-Monitor Setup**

**Ultimate CubeSat Control Center:**

| Monitor/Tab | Dashboard | URL |
|-------------|-----------|-----|
| **Tab 1** | ESP32-CAM Live Video | `http://10.112.78.75/` |
| **Tab 2** | Ground Station Status | `http://10.112.78.40/` |
| **Tab 3** | NASA OpenMCT Telemetry | `http://localhost:8080` |

All three pulling data from the same WiFi network! 🎯

---

## ✅ **Summary**

**Simple Dashboard (Built-in):**
- Just open: `http://10.112.78.40/`
- No setup needed
- Shows JSON telemetry

**NASA OpenMCT (Professional):**
- Run: `cd /home/siddhartha/openmct && npm start`
- Open: `http://localhost:8080`
- Find: "CubeSat Project" folder
- Create plots and visualizations

**Both are ready to display live telemetry!** 🚀📊

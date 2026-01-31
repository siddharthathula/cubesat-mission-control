# 🚀 Starting NASA OpenMCT - Quick Guide

## **📊 Your Ground Station is Already Working!**

**✅ Web Dashboard Live:** `http://10.112.78.40/`  
**✅ Telemetry Streaming:** Live data available  
**✅ Camera Feed:** `http://10.112.78.75/`

---

## **🎯 To Start NASA OpenMCT:**

### **Step 1: Open New Terminal**

Press **Ctrl+Alt+T** or open a new terminal tab

### **Step 2: Start OpenMCT Server**

```bash
cd /home/siddhartha/openmct
npm start
```

**Wait for this message:**
```
Webpack compiled successfully!
Server listening on port 8080
```

### **Step 3: Open in Browser**

Open your browser and go to:
```
http://localhost:8080
```

### **Step 4: Find CubeSat Data**

In OpenMCT:
1. Look at the left sidebar
2. Find **"CubeSat Project"** folder
3. Click to expand
4. You'll see **"CubeSat Telemetry"** with 36 sensors

### **Step 5: Create Your First Visualization**

**Option A: Quick View**
- Drag "CubeSat Telemetry" to the workspace
- Creates a table with all live data

**Option B: Custom Plot**
1. Right-click "CubeSat Telemetry"
2. Choose **"Create" → "Plot"**
3. Click **"+ Add Telemetry"**
4. Select sensors (e.g., Temperature, Altitude)
5. Watch live graphs!

---

## **📈 Example Plots to Try:**

### **1. Environmental Monitoring**
- Add: Temperature, Pressure, Altitude
- See real-time environmental changes

### **2. Motion Sensors**
- Add: Accel X, Accel Y, Accel Z
- Monitor satellite attitude

### **3. Power System**
- Add: Solar Voltage, Battery Voltage
- Track power generation

---

## **💡 Pro Tips:**

### **Real-time Mode**
- Click clock icon (bottom-left)
- Select "Realtime"
- Choose time window (1 min, 5 min, etc.)

### **LAD Table (Latest Values)**
- Right-click "CubeSat Telemetry"
- Choose "Create" → "LAD Table"
- Shows latest value for each sensor

### **Multiple Plots**
- Create different plots for different sensor groups
- Arrange side-by-side for comprehensive view

---

## **🎬 Full Setup - 3 Dashboards:**

**Tab 1:** ESP32-CAM  
```
http://10.112.78.75/
```

**Tab 2:** Ground Station Status  
```
http://10.112.78.40/
```

**Tab 3:** NASA OpenMCT Telemetry  
```
http://localhost:8080
```

**All pulling from the same CubeSat!** 🛰️

---

## **❓ Troubleshooting:**

### **"No telemetry available"**

Test the endpoint first:
```
http://10.112.78.40/telemetry
```
Should show JSON with sensor data

### **OpenMCT won't start**

Make sure you're in the right directory:
```bash
cd /home/siddhartha/openmct
ls  # Should see package.json
npm start
```

### **Port 8080 already in use**

Kill existing process:
```bash
pkill -f "npm start"
# Then try again
npm start
```

---

## **✅ You're Ready!**

Just run:
```bash
cd /home/siddhartha/openmct
npm start
```

Then open `http://localhost:8080` and explore! 🚀📊

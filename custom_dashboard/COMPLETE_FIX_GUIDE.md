# 🔧 **Complete Dashboard & OpenMCT Fix Guide**

## **Issues Found:**

![ESP32-CAM Offline](/home/siddhartha/.gemini/antigravity/brain/ad1524a7-7043-45e7-a4cf-61303db4b75c/esp32_cam_unreachable_1769819781046.png)

![Dashboard Status](/home/siddhartha/.gemini/antigravity/brain/ad1524a7-7043-45e7-a4cf-61303db4b75c/dashboard_overview_status_1769819804974.png)

---

## **Problem 1: ESP32-CAM is Offline** ❌

**Status:** `http://10.112.78.75/` is unreachable

**Possible causes:**
- Camera not powered on
- Not connected to WiFi
- IP address changed
- Network issue

### **Fix for ESP32-CAM:**

**Option A: Check if camera is on a different IP**
```bash
# Scan your network for ESP32-CAM
nmap -sn 10.112.78.0/24 | grep "10.112.78"
```

**Option B: Connect to camera via serial and check IP**
1. Connect ESP32-CAM via USB-TTL
2. Open serial monitor (115200 baud)
3. Reset camera
4. Look for: `Camera Ready! IP address: http://10.112.78.XX`

**Option C: Use the default IP (if in AP mode)**
- If camera is in WiFi **Access Point mode**: `http://192.168.4.1/`
- Update dashboard HTML to use this IP instead

---

## **Problem 2: Python Server Serving OLD Code** ❌

**Status:** Server still serves old `main.js` with `/telemetry` instead of `http://10.112.78.40/telemetry`

**This is why:**
- ✗ Graphs are blank
- ✗ Telemetry not updating
- ✗ Camera not showing

### **Fix: Restart Python Server**

**Step 1:** Find the terminal running the server

**Step 2:** Stop it
```
Press Ctrl+C
```

**Step 3:** Restart
```bash
cd /home/siddhartha/Desktop/Antigravity/sat/custom_dashboard
python3 -m http.server 8000
```

**Step 4:** Hard refresh browser
```
Press Ctrl+Shift+R
```

---

## **Problem 3: OpenMCT Not Working** ❌

OpenMCT needs to:
1. **Be running** (`npm start` in `/home/siddhartha/openmct`)
2. **Have correct IP** in `cubesat-plugin.js`

### **Fix OpenMCT:**

**Step 1: Start OpenMCT server**
```bash
cd /home/siddhartha/openmct
npm start
```

**Step 2: Verify plugin configuration**

Check `/home/siddhartha/openmct/cubesat-plugin.js` line 123:
```javascript
var endpoint = 'http://10.112.78.40/telemetry'; // Should be this!
```

**Step 3: Open OpenMCT**
```
http://localhost:8080/
```

---

## **Complete Startup Sequence:**

### **Terminal 1: Ground Station Upload (One-time)**
```bash
cd /home/siddhartha/Desktop/Antigravity/sat/firmware/ground_station_pio
# Stop any existing monitor
Ctrl+C
# Upload fixed firmware
pio run --target upload
# Start monitor
pio device monitor -b 115200
```

### **Terminal 2: Dashboard Web Server**
```bash
cd /home/siddhartha/Desktop/Antigravity/sat/custom_dashboard
python3 -m http.server 8000
```

### **Terminal 3: OpenMCT Server**
```bash
cd /home/siddhartha/openmct
npm start
```

### **Browser Tabs:**
1. **Dashboard:** `http://localhost:8000/` (graphs + camera)
2. **OpenMCT:** `http://localhost:8080/` (advanced telemetry)
3. **Camera Direct:** `http://10.112.78.75/` (verify camera is online)
4. **Telemetry Direct:** `http://10.112.78.40/telemetry` (verify ground station)

---

## **📋 Checklist:**

### **Before Starting:**
- [ ] ESP32-CAM powered on
- [ ] ESP32 Ground Station powered on  
- [ ] ESP32 Transmitter powered on
- [ ] All on same WiFi network ("WiFi" / "wordpass")

### **Terminal Setup:**
- [ ] Terminal 1: Ground station monitor running
- [ ] Terminal 2: Dashboard server running (`port 8000`)
- [ ] Terminal 3: OpenMCT server running (`port 8080`)

### **What Should Work:**
- [ ] Dashboard shows live graphs
- [ ] Dashboard shows camera feed
- [ ] Servo controls send commands
- [ ] OpenMCT displays telemetry
- [ ] RSSI/SNR values updating

---

## **Quick Test Commands:**

**Test camera:**
```bash
curl http://10.112.78.75/
# Should return HTML
```

**Test telemetry:**
```bash
curl http://10.112.78.40/telemetry
# Should return JSON with sensor data
```

**Test dashboard code:**
```bash
curl http://localhost:8000/main.js | grep "API_URL"
# Should show: const API_URL = 'http://10.112.78.40/telemetry';
```

---

## **Still Not Working?**

### **If camera still offline:**
1. Check ESP32-CAM serial monitor for its actual IP
2. Use that IP in the dashboard
3. Or use camera in AP mode: `192.168.4.1`

### **If graphs still blank:**
1. Hard refresh: `Ctrl+Shift+R`
2. Check console (F12) for errors
3. Verify: `http://localhost:8000/main.js` line 5

### **If OpenMCT shows no data:**
1. Check terminal shows `npm start` is running
2. Check plugin has correct IP
3. Clear browser cache

---

## **Summary:**

**Issues:**
1. ❌ ESP32-CAM offline (10.112.78.75 unreachable)
2. ❌ Python server needs restart (serving old code)
3. ❌ OpenMCT may not be running

**Fixes:**
1. ✅ Find/fix ESP32-CAM IP address
2. ✅ Restart dashboard server (`Ctrl+C` → `python3 -m http.server 8000`)
3. ✅ Start OpenMCT (`cd ~/openmct && npm start`)

**Then:**
- Dashboard: `http://localhost:8000/`
- OpenMCT: `http://localhost:8080/`

🚀 **Everything will work!**

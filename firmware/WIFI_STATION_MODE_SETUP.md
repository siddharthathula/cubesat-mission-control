# ✅ WiFi Station Mode - Camera + Dashboard Integration

## 🎯 Problem Solved!

**OLD (Access Point mode):**
```
❌ Ground Station creates WiFi "CubeSat_GroundStation"
❌ Your devices connect to ground station
❌ Camera on different WiFi
❌ Can't access camera and dashboard together!
```

**NEW (Station mode):**
```
✅ Ground Station connects to YOUR WiFi
✅ Camera connects to YOUR WiFi
✅ Phone/Laptop on YOUR WiFi
✅ All devices on same network!
✅ Access everything together! 🎉
```

---

## 🔧 Setup Instructions

### **Step 1: Edit Receiver Code**

**Open:** `/sat/firmware/groundstation_receiver.ino`

**Find these lines (around line 20):**
```cpp
// WiFi Station Settings (Connect to YOUR WiFi)
const char *wifi_ssid = "YourWiFiName";      // ← CHANGE THIS!
const char *wifi_password = "YourPassword";  // ← CHANGE THIS!
```

**Change to YOUR WiFi:**
```cpp
// Example with home WiFi:
const char *wifi_ssid = "MyHomeWiFi";
const char *wifi_password = "MyPassword123";

// OR with phone hotspot:
const char *wifi_ssid = "Siddhartha's iPhone";
const char *wifi_password = "hotspot2026";
```

### **Step 2: Upload Receiver**

```bash
Arduino IDE → groundstation_receiver.ino
Board: ESP32 Dev Module
Port: /dev/ttyACM0
Upload Speed: 115200
Click Upload (hold BOOT)
```

### **Step 3: Check Serial Monitor**

**Should see:**
```
[WiFi] Connecting to MyHomeWiFi...
..........
✓ WiFi connected!
✓ IP Address: 192.168.1.100  ← Note this IP!
✓ mDNS responder started: cubesat.local
[HTTP] Server started on port 80

╔═══════════════════════════════════════╗
║  DASHBOARDS:                         ║
║  • Custom:  http://192.168.1.100    ║
║  • OpenMCT: http://192.168.1.100/openmct ║
╚═══════════════════════════════════════╝

📡 Listening for LoRA packets...
```

**Important:** Note the IP address (192.168.1.100 in example)

---

## 🌐 Network Setup

### **All Devices on Same WiFi:**

```
Your WiFi Router (MyHomeWiFi)
         │
    ┌────┴────┬────────┬─────────────┐
    │         │        │             │
Phone/PC  ESP32-CAM  Ground      Satellite
           │      Station ESP32   (LoRA)
           │         │
      Camera    Dashboard
      Stream    Server
```

**Network:**
- Phone/PC: `192.168.1.50` (auto)
- ESP32-CAM: `192.168.1.101` (auto)
- Ground Station: `192.168.1.100` (auto)

**All can see each other!** ✅

---

## 📱 How to Access

### **1. Connect Devices to WiFi**

**Phone/Laptop:**
```
WiFi: MyHomeWiFi
Password: MyPassword123
```

**ESP32-CAM:**
```cpp
// In ESP32-CAM code:
const char* ssid = "MyHomeWiFi";
const char* password = "MyPassword123";
```

**Ground Station:**
```cpp
// Already updated in receiver code
const char *wifi_ssid = "MyHomeWiFi";
const char *wifi_password = "MyPassword123";
```

### **2. Find IP Addresses**

**Ground Station IP:**
- Check serial monitor
- OR use: `http://cubesat.local`

**ESP32-CAM IP:**
- Check ESP32-CAM serial monitor
- Usually shows: `Camera Ready! http://192.168.1.101`

### **3. Open in Browser**

**Dashboard:**
```
http://192.168.1.100/           ← Custom dashboard
http://192.168.1.100/openmct   ← NASA OpenMCT
```

**Camera Stream:**
```
http://192.168.1.101/           ← Camera video
```

**Open BOTH in different browser tabs!** 🎥📊

---

## 🎥 ESP32-CAM Integration

### **ESP32-CAM Code (Example):**

```cpp
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "MyHomeWiFi";      // Same WiFi!
const char* password = "MyPassword123";

void setup() {
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.print("Camera Ready! http://");
  Serial.println(WiFi.localIP());
  
  // Start camera server on port 80
  server.begin();
}
```

**Key:** All devices use SAME WiFi credentials!

---

## 📊 Multi-Tab Setup

**Browser Layout:**

```
╔════════════════════════════════════════════╗
║ Tab 1: Dashboard                           ║
║ http://192.168.1.100                       ║
║ ┌────────────────────────────────────────┐ ║
║ │ Telemetry, Graphs, Servo Control       │ ║
║ └────────────────────────────────────────┘ ║
╠════════════════════════════════════════════╣
║ Tab 2: Camera                              ║
║ http://192.168.1.101                       ║
║ ┌────────────────────────────────────────┐ ║
║ │ Live video stream from CubeSat         │ ║
║ └────────────────────────────────────────┘ ║
╠════════════════════════════════════════════╣
║ Tab 3: NASA OpenMCT (Optional)             ║
║ http://192.168.1.100/openmct              ║
║ ┌────────────────────────────────────────┐ ║
║ │ Professional telemetry analysis         │ ║
║ └────────────────────────────────────────┘ ║
╚════════════════════════════════════════════╝
```

**All tabs work simultaneously!** 🎉

---

## 🔍 Troubleshooting

### **Ground Station Not Connecting?**

**Check Serial Monitor:**
```
✗ WiFi connection FAILED!
  Check SSID and password in code
```

**Fix:**
1. Verify WiFi name is EXACTLY correct (case-sensitive!)
2. Verify password is correct
3. Make sure WiFi is 2.4GHz (ESP32 doesn't support 5GHz!)
4. WiFi router must be powered on

### **Can't Find IP Address?**

**Option 1: Use mDNS**
```
http://cubesat.local/
```

**Option 2: Check Router**
- Router admin page → Connected Devices
- Look for "ESP32" or "cubesat"

**Option 3: IP Scanner**
```bash
# Linux/Mac:
arp -a | grep esp

# Or use app like "Fing" on phone
```

### **Camera and Dashboard Different IPs?**

**This is normal!** Each device gets its own IP:
- Ground Station: `192.168.1.100`
- Camera: `192.168.1.101`
- Phone: `192.168.1.50`

All on same network = all can communicate ✅

---

## 🎯 Comparison: AP vs Station Mode

| Feature | AP Mode (OLD) | Station Mode (NEW) |
|---------|---------------|-------------------|
| WiFi network | Ground station creates | Connects to yours |
| Camera access | ❌ Different network | ✅ Same network |
| Dashboard access | ✅ | ✅ |
| Internet | ❌ No | ✅ Yes (if WiFi has it) |
| Multiple devices | Limited | ✅ All on network |
| Phone hotspot | ❌ Can't use | ✅ Works great |

---

## 📱 Phone Hotspot Setup

**Perfect for field testing!**

### **1. Enable Phone Hotspot**

**iPhone:**
```
Settings → Personal Hotspot → ON
Note the WiFi name and password
```

**Android:**
```
Settings → Network → Hotspot → ON
Note the WiFi name and password
```

### **2. Update Receiver Code**

```cpp
const char *wifi_ssid = "Siddhartha's iPhone";  // From hotspot
const char *wifi_password = "abc12345";          // From hotspot
```

### **3. Update ESP32-CAM Code**

```cpp
const char* ssid = "Siddhartha's iPhone";      // Same!
const char* password = "abc12345";              // Same!
```

### **4. Access from Phone**

**Phone is now the router!**
```
Dashboard: http://192.168.43.100  (depends on phone)
Camera: http://192.168.43.101
```

**Use mDNS:**
```
http://cubesat.local/
```

---

## ✅ Complete Setup Checklist

**Before Upload:**
- [ ] WiFi SSID correct in receiver code
- [ ] WiFi password correct in receiver code
- [ ] WiFi is 2.4GHz (not 5GHz)
- [ ] Same WiFi credentials in ESP32-CAM code

**After Upload:**
- [ ] Serial shows "WiFi connected"
- [ ] Note IP address from serial
- [ ] Ground station accessible at IP
- [ ] Camera accessible at its IP
- [ ] Both work in separate tabs

---

## 🎥 Embedding Camera in Dashboard

**Optional: Add camera iframe to dashboard**

**In dashboard HTML:**
```html
<div class="camera-feed">
  <h2>📷 Live Camera Feed</h2>
  <iframe src="http://192.168.1.101" 
          width="640" 
          height="480" 
          frameborder="0">
  </iframe>
</div>
```

**Now camera is embedded in dashboard!** 📊🎥

---

## 🚀 Final Network Diagram

```
Internet ← Your WiFi Router (2.4GHz)
             192.168.1.1
                 │
    ┌────────────┼────────────┬─────────────┐
    │            │            │             │
Your Phone   Ground      ESP32-CAM    Satellite
192.168.1.50  Station    192.168.1.101  (LoRA)
              ESP32
           192.168.1.100
              │
         LoRA Module
              │
          (receives)
              │
         CubeSat TX
```

**Workflow:**
1. Satellite sends LoRA → Ground station receives
2. Ground station HTTP server → Phone/PC
3. ESP32-CAM streams → Phone/PC
4. Both accessible simultaneously! ✅

---

**Your CubeSat now has camera + dashboard on the same network!** 🎥📡🚀

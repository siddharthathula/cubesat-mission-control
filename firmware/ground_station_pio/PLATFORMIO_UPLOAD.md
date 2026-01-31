# PlatformIO Ground Station Upload Guide

## 🚀 **Quick Upload with PlatformIO**

### **Method 1: VS Code with PlatformIO Extension**

1. **Open project:**
   ```bash
   cd /home/siddhartha/Desktop/Antigravity/sat/firmware/ground_station_pio
   code .
   ```

2. **PlatformIO will auto-detect** the project

3. **Click Upload button** (→ icon) in bottom toolbar
   - OR press `Ctrl+Alt+U`

4. **Monitor output:**
   - Click "Serial Monitor" icon in bottom toolbar
   - OR press `Ctrl+Alt+S`

---

### **Method 2: Command Line (Faster!)**

```bash
cd /home/siddhartha/Desktop/Antigravity/sat/firmware/ground_station_pio

# Upload to ESP32
pio run --target upload

# Upload and immediately open serial monitor
pio run --target upload && pio device monitor
```

**That's it!** No BOOT button needed, PlatformIO handles it automatically! ✅

---

## 📊 **What You'll See:**

```bash
$ pio run --target upload

Processing esp32dev (platform: espressif32; board: esp32dev; framework: arduino)
----------------------------------------
Verbose mode can be enabled via `-v, --verbose` option
CONFIGURATION: ...
PLATFORM: Espressif 32 (6.0.0) > Espressif ESP32 Dev Module
HARDWARE: ESP32 240MHz, 320KB RAM, 4MB Flash
Library Manager: Installing dependencies...
...
Building in release mode
...
RAM:   [==        ]  7.1% (used 23304 bytes from 327680 bytes)
Flash: [===       ]  27.2% (used 356979 bytes from 1310720 bytes)

Configuring upload protocol...
AVAILABLE: cmsis-dap, esp-bridge, esp-prog, espota, esptool, iot-bus-jtag, jlink, minimodule, olimex-arm-usb-ocd, olimex-arm-usb-ocd-h, olimex-arm-usb-tiny-h, olimex-jtag-tiny, tumpa
CURRENT: upload_protocol = esptool
Looking for upload port...
Auto-detected: /dev/ttyACM0

Uploading .pio/build/esp32dev/firmware.bin
esptool.py v4.5.1
Serial port /dev/ttyACM0
Connecting...
Chip is ESP32-D0WDQ6 (revision v1.0)
...
Hash of data verified.

Leaving...
Hard resetting via RTS pin...
========================= [SUCCESS] Took 15.23 seconds =========================
```

---

## 🔧 **Troubleshooting:**

### **Port not found?**

```bash
# List available ports
pio device list

# Change port in platformio.ini:
upload_port = /dev/ttyUSB0  # or whatever shows up
```

### **Upload fails?**

```bash
# Hold BOOT button manually during upload
# Watch for "Connecting..." then hold BOOT for 2 seconds

# OR try slower upload speed in platformio.ini:
upload_speed = 115200  # Already set!
```

### **Libraries not found?**

```bash
# Reinstall dependencies
pio pkg install
```

---

## ⚡ **Advantages of PlatformIO:**

✅ **Auto-detects port** - No manual selection  
✅ **Auto-installs libraries** - Just upload!  
✅ **Better error messages** - Easier debugging  
✅ **Faster compilation** - Uses ccache  
✅ **Version control** - Libraries locked to versions  
✅ **No BOOT button** (usually) - esptool handles it  

---

## 📝 **Project Structure:**

```
ground_station_pio/
├── platformio.ini       # Project config (board, libraries)
├── src/
│   └── main.cpp        # Your receiver code (WiFi: "WiFi" / "wordpass")
└── .pio/               # Auto-generated (build files)
```

---

## 🎯 **Quick Commands:**

```bash
# Upload code
pio run -t upload

# Serial monitor
pio device monitor -b 115200

# Upload + Monitor (one command!)
pio run -t upload && pio device monitor

# Clean build
pio run -t clean

# Update libraries
pio pkg update
```

---

**Your code is ready! Just run:**
```bash
cd /home/siddhartha/Desktop/Antigravity/sat/firmware/ground_station_pio
pio run -t upload
```

**Easy! 🚀** No Arduino IDE hassles!

# ESP32-CAM Setup Guide - OV3660 Camera Module

## 📷 Camera Module Information

**Model:** OV3660 (ESP32-CAM)  
**Resolution:** 1600x1200 (UXGA)  
**Stream URL:** `http://192.168.4.1:81/stream`  
**Still Image URL:** `http://192.168.4.1/capture`

---

## ⚙️ Optimal Camera Settings

Based on your configuration for CubeSat telemetry streaming:

### Image Quality Settings

| Parameter | Value | Notes |
|-----------|-------|-------|
| **Resolution** | 1600x1200 (UXGA) | High quality for telemetry |
| **Quality** | 63 | Good balance (0=worst, 63=best) |
| **Brightness** | -3 to 3 | Adjust based on lighting |
| **Contrast** | -3 to 3 | Default: 0 |
| **Saturation** | -4 to 4 | Default: 0 |
| **Sharpness** | -3 to 3 | Default: 0 |
| **De-Noise** | Auto | Reduces image noise |
| **Exposure Level** | -5 to 5 | Adjust for indoor/outdoor |
| **Gain Ceiling** | 0 to 511 | Default: middle range |

### Feature Toggles (Recommended Settings)

| Feature | Status | Purpose |
|---------|--------|---------|
| **AWB Enable** | ✅ ON | Auto White Balance |
| **Advanced AWB** | ⚪ OFF | Keep simple for telemetry |
| **Manual AWB** | ⚪ OFF | Let camera auto-adjust |
| **AEC Enable** | ✅ ON | Auto Exposure Control |
| **Night Mode** | ⚪ OFF | Use only in dark conditions |
| **AGC** | ✅ ON | Auto Gain Control |
| **GMA Enable** | ✅ ON | Gamma correction |
| **Lens Correction** | ✅ ON | Reduces distortion |
| **H-Mirror** | ⚪ OFF | Horizontal flip (adjust as needed) |
| **V-Flip** | ⚪ OFF | Vertical flip (adjust as needed) |
| **BPC** | ⚪ OFF | Bad Pixel Correction |
| **WPC** | ⚪ OFF | White Pixel Correction |
| **Color Bar** | ⚪ OFF | Test pattern (disable for normal use) |
| **LED Intensity** | 0 to 255 | Built-in flash LED brightness |

---

## 🔌 ESP32-CAM Wiring

### Pin Connections

```
ESP32-CAM Module
├─ 5V → External 5V supply (NOT ESP32 3.3V!)
├─ GND → Common ground
├─ U0R (GPIO 3) → FTDI RX (for programming)
├─ U0T (GPIO 1) → FTDI TX (for programming)
└─ IO0 → GND (during upload only)
```

**⚠️ Programming Mode:**
- Connect IO0 to GND
- Press RESET button
- Upload code
- **Disconnect IO0 from GND**
- Press RESET to run

### Camera Pin Assignment (Internal - Pre-wired)

| Camera Signal | ESP32-CAM Pin |
|---------------|---------------|
| SIOD (SDA) | GPIO 26 |
| SIOC (SCL) | GPIO 27 |
| VSYNC | GPIO 25 |
| HREF | GPIO 23 |
| PCLK | GPIO 22 |
| XCLK | GPIO 0 |
| D7 | GPIO 35 |
| D6 | GPIO 34 |
| D5 | GPIO 39 |
| D4 | GPIO 36 |
| D3 | GPIO 21 |
| D2 | GPIO 19 |
| D1 | GPIO 18 |
| D0 | GPIO 5 |
| RESET | GPIO 15 |
| PWDN | GPIO 32 |

---

## 💻 ESP32-CAM Firmware Setup

### 1. Install Required Libraries

```
Arduino IDE → Tools → Manage Libraries:
1. ESP32 (Board Manager)
```

### 2. Board Settings

```
Board: "AI Thinker ESP32-CAM"
Upload Speed: 115200
Flash Frequency: 80MHz
Flash Mode: QIO
Partition Scheme: Huge APP (3MB No OTA)
Port: /dev/ttyUSB0 (or COM port)
```

### 3. Basic Camera Stream Code

```cpp
#include "esp_camera.h"
#include <WiFi.h>
#include "esp_http_server.h"

// WiFi credentials (connect to ground station AP)
const char* ssid = "CubeSat_GroundStation";
const char* password = "satellite2024";

// Camera pins for AI-Thinker ESP32-CAM
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

void setup() {
  Serial.begin(115200);
  
  // Configure camera
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  
  // Frame size and quality
  config.frame_size = FRAMESIZE_UXGA;  // 1600x1200
  config.jpeg_quality = 10;  // 0-63 (lower = better quality)
  config.fb_count = 2;
  
  // Initialize camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed: 0x%x", err);
    return;
  }
  
  // Apply settings (as per your screenshot)
  sensor_t * s = esp_camera_sensor_get();
  s->set_brightness(s, 0);     // -2 to 2
  s->set_contrast(s, 0);       // -2 to 2
  s->set_saturation(s, 0);     // -2 to 2
  s->set_sharpness(s, 0);      // -2 to 2
  s->set_denoise(s, 0);        // 0 to 8
  s->set_gainceiling(s, GAINCEILING_2X);  // Image gain
  s->set_quality(s, 10);       // 0 to 63
  s->set_whitebal(s, 1);       // AWB enable
  s->set_awb_gain(s, 1);       // AWB gain enable
  s->set_wb_mode(s, 0);        // 0 = auto
  s->set_exposure_ctrl(s, 1);  // AEC enable
  s->set_aec2(s, 0);           // AEC DSP
  s->set_ae_level(s, 0);       // -2 to 2
  s->set_aec_value(s, 300);    // 0 to 1200
  s->set_gain_ctrl(s, 1);      // AGC enable
  s->set_agc_gain(s, 0);       // 0 to 30
  s->set_bpc(s, 0);            // BPC off
  s->set_wpc(s, 1);            // WPC on
  s->set_raw_gma(s, 1);        // GMA enable
  s->set_lenc(s, 1);           // Lens correction
  s->set_hmirror(s, 0);        // Horizontal mirror
  s->set_vflip(s, 0);          // Vertical flip
  s->set_dcw(s, 1);            // DCW (downsize enable)
  s->set_colorbar(s, 0);       // Color bar off
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("Camera Stream: http://");
  Serial.print(WiFi.localIP());
  Serial.println(":81/stream");
  
  // Start camera server
  startCameraServer();
}

void loop() {
  delay(1000);
}
```

---

## 🌐 Network Configuration

### IP Addresses

**Camera on Ground Station Network:**
```
Ground Station AP: 192.168.4.1
Camera (ESP32-CAM): 192.168.4.2 (DHCP assigned)
Stream URL: http://192.168.4.2:81/stream
Control URL: http://192.168.4.2:80
```

### Accessing Camera

**From Custom Dashboard:**
```javascript
// In main.js - Camera widget
const cameraFrame = document.getElementById('cameraFrame');
cameraFrame.src = 'http://192.168.4.2:81/stream';
```

**From Browser Directly:**
```
Live Stream: http://192.168.4.2:81/stream
Still Image: http://192.168.4.2/capture
Settings Page: http://192.168.4.2
```

---

## 🎛️ Runtime Control API

### HTTP Endpoints

**Get Still Image:**
```bash
curl http://192.168.4.2/capture -o image.jpg
```

**Adjust Settings:**
```bash
# Change quality (0-63)
curl "http://192.168.4.2/control?var=quality&val=10"

# Change resolution
curl "http://192.168.4.2/control?var=framesize&val=13"  # 13 = UXGA

# Toggle flash LED
curl "http://192.168.4.2/control?var=led_intensity&val=255"
```

**Available Control Variables:**
- `framesize`: 0-13 (0=QVGA, 13=UXGA)
- `quality`: 0-63
- `brightness`: -2 to 2
- `contrast`: -2 to 2
- `saturation`: -2 to 2
- `sharpness`: -2 to 2
- `denoise`: 0-8
- `awb`: 0/1
- `aec`: 0/1
- `agc`: 0/1
- `hmirror`: 0/1
- `vflip`: 0/1
- `led_intensity`: 0-255

---

## 📏 Resolution Options

| Resolution | Size | Frame Size Constant | Value |
|------------|------|---------------------|-------|
| QVGA | 320x240 | FRAMESIZE_QVGA | 0 |
| CIF | 400x296 | FRAMESIZE_CIF | 1 |
| VGA | 640x480 | FRAMESIZE_VGA | 2 |
| SVGA | 800x600 | FRAMESIZE_SVGA | 3 |
| XGA | 1024x768 | FRAMESIZE_XGA | 4 |
| HD | 1280x720 | FRAMESIZE_HD | 5 |
| SXGA | 1280x1024 | FRAMESIZE_SXGA | 6 |
| **UXGA** | **1600x1200** | **FRAMESIZE_UXGA** | **13** ← Your setting |

**Recommended for dashboard:**
- **Live streaming:** SVGA (800x600) - Good quality, low latency
- **Still capture:** UXGA (1600x1200) - High quality
- **Low bandwidth:** VGA (640x480)

---

## 🔧 Troubleshooting

### Camera Not Detected

**Check:**
```cpp
// In setup(), after esp_camera_init():
if (err != ESP_OK) {
  Serial.printf("Camera init failed with error 0x%x", err);
  // Common errors:
  // 0x20001 = Camera sensor not found
  // 0x20002 = Camera probe failed
}
```

**Solutions:**
- Check power (needs 5V, not 3.3V!)
- Press RESET button
- Verify camera ribbon cable connected properly
- Try different camera module (might be defective)

### WiFi Connection Issues

```cpp
// Add timeout and retry
int attempts = 0;
while (WiFi.status() != WL_CONNECTED && attempts < 20) {
  delay(500);
  Serial.print(".");
  attempts++;
}

if (WiFi.status() != WL_CONNECTED) {
  Serial.println("\nWiFi connection failed!");
  // Try AP mode instead
}
```

### Stream Not Loading in Dashboard

**CORS Issue:**
Make sure camera server has CORS headers:
```cpp
httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
```

**Firewall:**
Check if port 81 is open:
```bash
telnet 192.168.4.2 81
```

### Poor Image Quality

**Try these settings:**
```cpp
s->set_quality(s, 10);        // Lower = better (10 is good)
s->set_brightness(s, 1);      // Increase if too dark
s->set_gainceiling(s, GAINCEILING_4X);  // More gain in low light
s->set_aec_value(s, 500);     // Increase exposure time
```

---

## 🎥 Integration with Dashboard

### Custom Dashboard (index.html)

```html
<div class="camera-widget">
  <h3>Live Video Feed</h3>
  <img id="cameraStream" 
       src="http://192.168.4.2:81/stream" 
       alt="Camera offline"
       style="width: 100%; height: auto;">
</div>
```

### Error Handling

```javascript
// In main.js
const cameraStream = document.getElementById('cameraStream');

cameraStream.onerror = function() {
  console.warn('Camera stream offline');
  this.src = 'data:image/svg+xml,<svg xmlns="http://www.w3.org/2000/svg"><text y="50">Camera Offline</text></svg>';
};

cameraStream.onload = function() {
  console.log('Camera stream active');
};
```

---

## 📊 Performance Optimization

### For Real-time Dashboard

**Best settings for smooth streaming:**
```cpp
config.frame_size = FRAMESIZE_SVGA;  // 800x600
config.jpeg_quality = 12;            // Good quality
config.fb_count = 2;                 // Double buffering
```

**Expected frame rate:**
- UXGA (1600x1200): ~5-10 FPS
- SVGA (800x600): ~15-20 FPS
- VGA (640x480): ~20-25 FPS

### Power Consumption

| Mode | Current Draw |
|------|--------------|
| Idle | ~180mA |
| Streaming SVGA | ~300mA |
| Streaming UXGA | ~400mA |
| Flash LED ON | +150mA |

**Total system power with camera:** ~2A recommended

---

## ✅ Quick Test Checklist

- [ ] ESP32-CAM powers on (LED blinks)
- [ ] Connects to WiFi (check serial monitor)
- [ ] Can access settings page (http://192.168.4.2)
- [ ] Stream loads in browser (http://192.168.4.2:81/stream)
- [ ] Image quality acceptable
- [ ] Dashboard shows live feed
- [ ] Can capture still images
- [ ] Settings adjustments work
- [ ] Runs for 10+ minutes without crash

---

**Your ESP32-CAM is configured for CubeSat telemetry streaming! 📷🛰️**

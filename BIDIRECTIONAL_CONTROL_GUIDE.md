# Bidirectional Control Guide - Servos & MOSFETs

## 🎯 Overview

This guide explains how to add **command & control** capability to your CubeSat system, enabling you to control servos and MOSFETs from the dashboard.

---

## 📊 Architecture: Bidirectional Communication

```
┌─────────────────────────────────────────────────────────────────┐
│                    DASHBOARD (Browser)                          │
│  User clicks: "Activate Left Thruster"                         │
│  JavaScript: POST /command { "action": "thruster_left_on" }   │
└────────────────────────┬────────────────────────────────────────┘
                         ↓ HTTP POST (WiFi)
┌─────────────────────────────────────────────────────────────────┐
│              GROUND STATION (ESP32 #2)                          │
│  Receive HTTP POST → Build command packet → LoRA transmit      │
└────────────────────────┬────────────────────────────────────────┘
                         ↓ LoRA 433MHz
┌─────────────────────────────────────────────────────────────────┐
│                 SATELLITE (ESP32 #1)                            │
│  LoRA receive → Parse command → Execute action                 │
│  digitalWrite(MOSFET_PIN, HIGH) or servo.write(angle)         │
└─────────────────────────────────────────────────────────────────┘
```

---

## 🔧 Hardware Setup

### Satellite Connections

```
ESP32 Satellite
├─ MOSFET High Voltage Generator → GPIO 25
├─ Thruster Left MOSFET → GPIO 26
├─ Thruster Right MOSFET → GPIO 27
├─ Servo Left (TVC) → GPIO 32 (PWM)
└─ Servo Right (TVC) → GPIO 33 (PWM)
```

### Wiring Diagram

```
┌────────────────────────────────────────────────┐
│ ESP32 Pin 25 ──→ MOSFET Gate (HV Generator)  │
│                   MOSFET Drain ──→ HV Circuit │
│                   MOSFET Source ──→ GND       │
│                                                │
│ ESP32 Pin 32 ──→ Servo Left Signal (Orange)  │
│ 5V ──────────→ Servo Left VCC (Red)          │
│ GND ─────────→ Servo Left GND (Brown)        │
└────────────────────────────────────────────────┘
```

---

## 💻 Implementation

### Part 1: Update Satellite Firmware (ESP32 #1)

Add these sections to `cubesat_transmitter.ino`:

#### 1. Add Control Pins

```cpp
// Add to pin definitions section
#define PIN_MOSFET_HV      25  // High voltage generator
#define PIN_THRUSTER_LEFT  26  // Left thruster MOSFET
#define PIN_THRUSTER_RIGHT 27  // Right thruster MOSFET
#define PIN_SERVO_LEFT     32  // Left TVC servo (PWM)
#define PIN_SERVO_RIGHT    33  // Right TVC servo (PWM)
```

#### 2. Add Servo Library

```cpp
#include <ESP32Servo.h>

Servo servoLeft;
Servo servoRight;
```

#### 3. Initialize Outputs in setup()

```cpp
void setup() {
  // ... existing code ...
  
  // Initialize control pins
  pinMode(PIN_MOSFET_HV, OUTPUT);
  pinMode(PIN_THRUSTER_LEFT, OUTPUT);
  pinMode(PIN_THRUSTER_RIGHT, OUTPUT);
  
  digitalWrite(PIN_MOSFET_HV, LOW);      // OFF by default
  digitalWrite(PIN_THRUSTER_LEFT, LOW);
  digitalWrite(PIN_THRUSTER_RIGHT, LOW);
  
  // Attach servos
  servoLeft.attach(PIN_SERVO_LEFT);
  servoRight.attach(PIN_SERVO_RIGHT);
  
  // Center servos to 90° (neutral position)
  servoLeft.write(90);
  servoRight.write(90);
  
  Serial.println("✓ Control outputs initialized");
}
```

#### 4. Add Command Reception in loop()

```cpp
void loop() {
  // Read sensors
  readSensors();
  updateGPS();
  transmitTelemetry();
  
  // **NEW: Check for incoming commands**
  receiveCommands();
  
  digitalWrite(LED_STATUS, !digitalRead(LED_STATUS));
  delay(1000);
}
```

#### 5. Implement Command Parser

```cpp
// ═══════════════════════════════════════════════════════════════
// COMMAND RECEPTION (NEW SECTION)
// ═══════════════════════════════════════════════════════════════

void receiveCommands() {
  // Check if LoRA has command packet
  int packetSize = LoRa.parsePacket();
  if (packetSize == 0) return;  // No packet
  
  String command = "";
  while (LoRa.available()) {
    command += (char)LoRa.read();
  }
  
  Serial.print("[CMD RX] ");
  Serial.println(command);
  
  // Parse and execute command
  executeCommand(command);
}

void executeCommand(String cmd) {
  // Command format: "ACTION:VALUE"
  // Examples: "HV:1", "THRUSTER_L:1", "SERVO_L:45"
  
  int colonIndex = cmd.indexOf(':');
  if (colonIndex == -1) return;  // Invalid format
  
  String action = cmd.substring(0, colonIndex);
  String value = cmd.substring(colonIndex + 1);
  
  // High Voltage Generator
  if (action == "HV") {
    int state = value.toInt();
    digitalWrite(PIN_MOSFET_HV, state);
    Serial.print("HV Generator: ");
    Serial.println(state ? "ON" : "OFF");
  }
  
  // Left Thruster
  else if (action == "THRUSTER_L") {
    int state = value.toInt();
    digitalWrite(PIN_THRUSTER_LEFT, state);
    Serial.print("Left Thruster: ");
    Serial.println(state ? "ON" : "OFF");
  }
  
  // Right Thruster
  else if (action == "THRUSTER_R") {
    int state = value.toInt();
    digitalWrite(PIN_THRUSTER_RIGHT, state);
    Serial.print("Right Thruster: ");
    Serial.println(state ? "ON" : "OFF");
  }
  
  // Left Servo Angle
  else if (action == "SERVO_L") {
    int angle = value.toInt();
    angle = constrain(angle, 0, 180);  // Safety limit
    servoLeft.write(angle);
    Serial.print("Left Servo: ");
    Serial.println(angle);
  }
  
  // Right Servo Angle
  else if (action == "SERVO_R") {
    int angle = value.toInt();
    angle = constrain(angle, 0, 180);
    servoRight.write(angle);
    Serial.print("Right Servo: ");
    Serial.println(angle);
  }
  
  // Emergency Shutdown
  else if (action == "EMERGENCY_STOP") {
    digitalWrite(PIN_MOSFET_HV, LOW);
    digitalWrite(PIN_THRUSTER_LEFT, LOW);
    digitalWrite(PIN_THRUSTER_RIGHT, LOW);
    servoLeft.write(90);
    servoRight.write(90);
    Serial.println("🚨 EMERGENCY SHUTDOWN EXECUTED!");
  }
}
```

---

### Part 2: Update Ground Station Firmware (ESP32 #2)

Add to `groundstation_receiver.ino`:

#### 1. Add Command Endpoint

```cpp
void setupHTTPRoutes() {
  server.on("/telemetry", HTTP_GET, handleTelemetry);
  server.on("/stats", HTTP_GET, handleStats);
  server.on("/health", HTTP_GET, handleHealth);
  
  // **NEW: Command endpoint**
  server.on("/command", HTTP_POST, handleCommand);
  server.on("/command", HTTP_OPTIONS, handleCORS);
  
  server.on("/", HTTP_GET, handleRoot);
  server.onNotFound(handle404);
}
```

#### 2. Implement Command Handler

```cpp
void handleCommand() {
  // CORS headers
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  
  if (server.method() != HTTP_POST) {
    server.send(405, "text/plain", "Method not allowed");
    return;
  }
  
  // Parse JSON body
  String body = server.arg("plain");
  StaticJsonDocument<256> doc;
  deserializeJson(doc, body);
  
  String action = doc["action"];
  int value = doc["value"];
  
  // Build command string
  String command = action + ":" + String(value);
  
  // Transmit via LoRA to satellite
  LoRa.beginPacket();
  LoRa.print(command);
  LoRa.endPacket();
  
  Serial.print("[CMD TX] ");
  Serial.println(command);
  
  // Respond to dashboard
  StaticJsonDocument<128> response;
  response["status"] = "sent";
  response["command"] = command;
  
  String responseStr;
  serializeJson(response, responseStr);
  server.send(200, "application/json", responseStr);
}
```

---

### Part 3: Update Dashboard JavaScript

Add to `main.js`:

#### 1. Command Sending Function

```javascript
async function sendCommand(action, value) {
    try {
        const response = await fetch('http://192.168.4.1/command', {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json',
            },
            body: JSON.stringify({
                action: action,
                value: value
            })
        });
        
        const result = await response.json();
        console.log('Command sent:', result);
        
        // Show feedback to user
        showNotification(`Command sent: ${action} = ${value}`);
    } catch (error) {
        console.error('Command failed:', error);
        showNotification('Error: Command failed', 'error');
    }
}
```

#### 2. Wire Up UI Controls

Already in your HTML, just need to add event listeners:

```javascript
// Initialize control event listeners
function initControlListeners() {
    // HV Generator Toggle
    const hvToggle = document.getElementById('hvGeneratorToggle');
    if (hvToggle) {
        hvToggle.addEventListener('change', (e) => {
            sendCommand('HV', e.target.checked ? 1 : 0);
        });
    }
    
    // Left Thruster Toggle
    const thrusterLeft = document.getElementById('thrusterLeftToggle');
    if (thrusterLeft) {
        thrusterLeft.addEventListener('change', (e) => {
            sendCommand('THRUSTER_L', e.target.checked ? 1 : 0);
        });
    }
    
    // Right Thruster Toggle
    const thrusterRight = document.getElementById('thrusterRightToggle');
    if (thrusterRight) {
        thrusterRight.addEventListener('change', (e) => {
            sendCommand('THRUSTER_R', e.target.checked ? 1 : 0);
        });
    }
    
    // Left Servo Slider
    const servoLeftSlider = document.getElementById('servoLeftAngle');
    if (servoLeftSlider) {
        servoLeftSlider.addEventListener('input', (e) => {
            document.getElementById('servoLeftValue').innerText = e.target.value + '°';
        });
        
        servoLeftSlider.addEventListener('change', (e) => {
            sendCommand('SERVO_L', parseInt(e.target.value));
        });
    }
    
    // Right Servo Slider
    const servoRightSlider = document.getElementById('servoRightAngle');
    if (servoRightSlider) {
        servoRightSlider.addEventListener('input', (e) => {
            document.getElementById('servoRightValue').innerText = e.target.value + '°';
        });
        
        servoRightSlider.addEventListener('change', (e) => {
            sendCommand('SERVO_R', parseInt(e.target.value));
        });
    }
    
    // Emergency Shutdown Button
    const emergencyBtn = document.getElementById('emergencyShutdown');
    if (emergencyBtn) {
        emergencyBtn.addEventListener('click', () => {
            if (confirm('⚠️ Execute EMERGENCY SHUTDOWN?\n\nThis will:\n- Disable HV Generator\n- Power down all thrusters\n- Center all servos to 90°')) {
                sendCommand('EMERGENCY_STOP', 1);
            }
        });
    }
}

// Call on page load
window.addEventListener('DOMContentLoaded', initControlListeners);
```

#### 3. Notification System

```javascript
function showNotification(message, type = 'success') {
    const notification = document.createElement('div');
    notification.className = `notification notification-${type}`;
    notification.innerText = message;
    notification.style.cssText = `
        position: fixed;
        top: 20px;
        right: 20px;
        background: ${type === 'error' ? '#e74c3c' : '#27ae60'};
        color: white;
        padding: 15px 25px;
        border-radius: 8px;
        z-index: 10000;
        animation: slideIn 0.3s ease;
    `;
    
    document.body.appendChild(notification);
    
    setTimeout(() => {
        notification.style.animation = 'slideOut 0.3s ease';
        setTimeout(() => notification.remove(), 300);
    }, 3000);
}
```

---

## 🧪 Testing Commands

### 1. Test via cURL (Terminal)

```bash
# Turn ON HV Generator
curl -X POST http://192.168.4.1/command \
  -H "Content-Type: application/json" \
  -d '{"action":"HV","value":1}'

# Set Left Servo to 45°
curl -X POST http://192.168.4.1/command \
  -H "Content-Type: application/json" \
  -d '{"action":"SERVO_L","value":45}'

# Emergency Stop
curl -X POST http://192.168.4.1/command \
  -H "Content-Type: application/json" \
  -d '{"action":"EMERGENCY_STOP","value":1}'
```

### 2. Test via Browser Console

```javascript
// Open dashboard → Press F12 → Console tab
fetch('http://192.168.4.1/command', {
    method: 'POST',
    headers: {'Content-Type': 'application/json'},
    body: JSON.stringify({action: 'THRUSTER_L', value: 1})
}).then(r => r.json()).then(console.log);
```

### 3. Monitor Satellite Serial

```
[CMD RX] THRUSTER_L:1
Left Thruster: ON
```

---

## 🔒 Safety Features

### Implemented Protections

```cpp
// 1. Angle Constraints
int angle = constrain(value.toInt(), 0, 180);

// 2. Default Safe State
void setup() {
  digitalWrite(PIN_MOSFET_HV, LOW);  // OFF by default
  servoLeft.write(90);                // Neutral position
}

// 3. Emergency Shutdown
if (action == "EMERGENCY_STOP") {
  digitalWrite(PIN_MOSFET_HV, LOW);
  digitalWrite(PIN_THRUSTER_LEFT, LOW);
  digitalWrite(PIN_THRUSTER_RIGHT, LOW);
  servoLeft.write(90);
  servoRight.write(90);
}

// 4. Watchdog (add this)
unsigned long lastCommandTime = 0;
#define COMMAND_TIMEOUT 5000  // 5 seconds

void loop() {
  // Auto-shutoff if no commands received
  if (millis() - lastCommandTime > COMMAND_TIMEOUT) {
    digitalWrite(PIN_THRUSTER_LEFT, LOW);
    digitalWrite(PIN_THRUSTER_RIGHT, LOW);
  }
}
```

---

## 📊 Command Protocol Specification

### Command Format

```
ACTION:VALUE

Examples:
HV:1                → High voltage ON
HV:0                → High voltage OFF
THRUSTER_L:1        → Left thruster ON
THRUSTER_R:0        → Right thruster OFF
SERVO_L:45          → Left servo to 45°
SERVO_R:135         → Right servo to 135°
EMERGENCY_STOP:1    → Emergency shutdown
```

### Packet Structure

| Field | Format | Example | Description |
|-------|--------|---------|-------------|
| Action | String | `SERVO_L` | Command type |
| Separator | Char | `:` | Delimiter |
| Value | Integer | `45` | Parameter value |

**Max packet size:** 50 bytes (LoRA limitation)

---

## 🎯 Complete Control Flow Example

```
┌─ USER ACTION (t=0ms) ──────────────────────────────────────────┐
│ User drags "Left Servo Angle" slider to 45°                    │
│ JavaScript fires: servoLeftSlider.onChange                     │
└─────────────────────┬──────────────────────────────────────────┘
                      ↓
┌─ DASHBOARD (t=5ms) ────────────────────────────────────────────┐
│ sendCommand('SERVO_L', 45)                                     │
│ POST http://192.168.4.1/command                               │
│ Body: {"action":"SERVO_L","value":45}                         │
└─────────────────────┬──────────────────────────────────────────┘
                      ↓ WiFi (2ms)
┌─ GROUND STATION (t=7ms) ───────────────────────────────────────┐
│ handleCommand() receives POST                                  │
│ Builds command: "SERVO_L:45"                                  │
│ LoRa.beginPacket()                                            │
│ LoRa.print("SERVO_L:45")                                      │
│ LoRa.endPacket()                                              │
└─────────────────────┬──────────────────────────────────────────┘
                      ↓ LoRA 433MHz (~50ms)
┌─ SATELLITE (t=57ms) ───────────────────────────────────────────┐
│ LoRa.parsePacket() = "SERVO_L:45"                            │
│ executeCommand("SERVO_L:45")                                  │
│ servoLeft.write(45)                                           │
│                                                               │
│ ⚙️ Servo physically moves to 45°                              │
└─────────────────────────────────────────────────────────────────┘

Total latency: ~60ms (user action → servo movement)
```

---

## 🔄 Full Duplex System

With bidirectional communication:

```
TELEMETRY (Satellite → Ground)
├─ Rate: 1 packet/second
├─ Content: 28 sensor values
└─ Priority: Continuous stream

COMMANDS (Ground → Satellite)
├─ Rate: On-demand (user triggered)
├─ Content: Single action command
└─ Priority: High (immediate execution)
```

**LoRA handles both simultaneously** because:
- Telemetry: Sent during `transmitTelemetry()` (once per second)
- Commands: Received during `receiveCommands()` (checked every loop)
- No collision because satellite TXs, then listens

---

## ⚠️ Important Notes

### 1. Power Considerations

```cpp
// MOSFETs can handle high current, but ESP32 GPIO cannot!
// Use MOSFET logic-level (gate voltage ~3.3V compatible)

// Recommended MOSFETs:
// - IRLZ44N (Logic-level N-channel, 47A, 55V)
// - IRL540N (Logic-level N-channel, 28A, 100V)
```

### 2. Servo Power

```cpp
// Servos draw significant current (500mA+ under load)
// DO NOT power from ESP32 3.3V/5V pins!
// Use external 5V regulator (e.g., LM7805 or DC-DC buck converter)
```

### 3. Flyback Diodes

```
Add 1N4007 diode across inductive loads (MOSFETs controlling motors):

MOSFET Drain ──┬──→ Motor/Thruster
               │
               ├──── Flyback Diode (cathode to +V)
               │
MOSFET Source ─┴──→ GND
```

---

## 📋 Quick Start Checklist

- [ ] Update satellite firmware with control pins & command parser
- [ ] Update ground station firmware with `/command` endpoint
- [ ] Add JavaScript event listeners to dashboard
- [ ] Wire servos to GPIOs 32/33 with external 5V power
- [ ] Wire MOSFETs to GPIOs 25/26/27 with pull-down resistors
- [ ] Add flyback diodes to inductive loads
- [ ] Upload both firmwares
- [ ] Test via cURL commands first
- [ ] Test via dashboard UI controls
- [ ] Verify emergency shutdown works

---

**Your CubeSat is now fully controllable from the dashboard! 🚀🎮**

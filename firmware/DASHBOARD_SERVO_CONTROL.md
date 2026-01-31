# Dashboard Servo Control - Complete Guide

## 🎮 System Overview

**Bidirectional Control Flow:**

```
DASHBOARD (Browser)
    ↓ HTTP POST
GROUND STATION (ESP32 Receiver)
    ↓ LoRA TX
SATELLITE (ESP32 Transmitter)
    ↓ Servo Movement
SERVOS (Left & Right)
```

---

## 📋 Implementation Steps

### **Part 1: Add Servo Control UI to Dashboard**

**File:** `/sat/dashboard/index.html`

**Add servo control panel:**

```html
<!-- Add after existing dashboard sections -->
<div class="control-panel">
  <h2>🎮 Servo Control (TVC)</h2>
  
  <div class="servo-controls">
    <!-- Left Servo -->
    <div class="servo-group">
      <label>Left Servo: <span id="servoLeftValue">90</span>°</label>
      <input type="range" 
             id="servoLeft" 
             min="0" 
             max="180" 
             value="90"
             oninput="updateServo('left', this.value)">
      <button onclick="centerServo('left')">Center</button>
    </div>
    
    <!-- Right Servo -->
    <div class="servo-group">
      <label>Right Servo: <span id="servoRightValue">90</span>°</label>
      <input type="range" 
             id="servoRight" 
             min="0" 
             max="180" 
             value="90"
             oninput="updateServo('right', this.value)">
      <button onclick="centerServo('right')">Center</button>
    </div>
    
    <!-- Preset Buttons -->
    <div class="preset-buttons">
      <button onclick="presetTVC('test')">Test Sweep</button>
      <button onclick="presetTVC('neutral')">Neutral (90°)</button>
      <button onclick="presetTVC('max-left')">Max Left</button>
      <button onclick="presetTVC('max-right')">Max Right</button>
    </div>
  </div>
</div>
```

**Add CSS styling:**

```css
/* In style.css or <style> tag */
.control-panel {
  background: linear-gradient(135deg, #1e3c72 0%, #2a5298 100%);
  padding: 20px;
  border-radius: 10px;
  margin: 20px 0;
  box-shadow: 0 4px 15px rgba(0,0,0,0.3);
}

.servo-controls {
  display: flex;
  flex-direction: column;
  gap: 20px;
}

.servo-group {
  background: rgba(255,255,255,0.1);
  padding: 15px;
  border-radius: 8px;
}

.servo-group label {
  display: block;
  margin-bottom: 10px;
  font-size: 16px;
  font-weight: bold;
  color: #fff;
}

.servo-group input[type="range"] {
  width: 100%;
  height: 8px;
  background: rgba(255,255,255,0.2);
  border-radius: 5px;
  outline: none;
}

.servo-group input[type="range"]::-webkit-slider-thumb {
  appearance: none;
  width: 20px;
  height: 20px;
  background: #00ff88;
  border-radius: 50%;
  cursor: pointer;
}

.servo-group button,
.preset-buttons button {
  background: #00ff88;
  color: #0a0e27;
  border: none;
  padding: 10px 20px;
  border-radius: 5px;
  cursor: pointer;
  font-weight: bold;
  margin: 5px;
  transition: all 0.3s;
}

.servo-group button:hover,
.preset-buttons button:hover {
  background: #00dd77;
  transform: translateY(-2px);
  box-shadow: 0 4px 10px rgba(0,255,136,0.4);
}

.preset-buttons {
  display: flex;
  gap: 10px;
  flex-wrap: wrap;
  margin-top: 15px;
}
```

---

### **Part 2: Add JavaScript Control Functions**

**File:** `/sat/dashboard/main.js`

**Add servo control functions:**

```javascript
// ═══════════════════════════════════════════════════════════════
// SERVO CONTROL FUNCTIONS
// ═══════════════════════════════════════════════════════════════

// Update servo position
function updateServo(servo, angle) {
  // Update display
  const valueElement = document.getElementById(`servo${servo.charAt(0).toUpperCase() + servo.slice(1)}Value`);
  valueElement.textContent = angle;
  
  // Send command to ground station
  sendServoCommand(servo, angle);
}

// Send servo command via HTTP to ground station
async function sendServoCommand(servo, angle) {
  try {
    const response = await fetch('http://192.168.4.1/servo', {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json'
      },
      body: JSON.stringify({
        servo: servo,      // 'left' or 'right'
        angle: parseInt(angle)
      })
    });
    
    if (response.ok) {
      console.log(`✓ Servo ${servo} set to ${angle}°`);
    } else {
      console.error('Servo command failed');
    }
  } catch (error) {
    console.error('Error sending servo command:', error);
  }
}

// Center servo to 90°
function centerServo(servo) {
  const slider = document.getElementById(`servo${servo.charAt(0).toUpperCase() + servo.slice(1)}`);
  slider.value = 90;
  updateServo(servo, 90);
}

// Preset TVC positions
function presetTVC(mode) {
  switch(mode) {
    case 'neutral':
      updateServo('left', 90);
      updateServo('right', 90);
      break;
      
    case 'max-left':
      updateServo('left', 45);
      updateServo('right', 45);
      break;
      
    case 'max-right':
      updateServo('left', 135);
      updateServo('right', 135);
      break;
      
    case 'test':
      // Test sweep
      let angle = 45;
      let direction = 1;
      const interval = setInterval(() => {
        updateServo('left', angle);
        updateServo('right', angle);
        angle += direction * 5;
        if (angle >= 135 || angle <= 45) direction *= -1;
        if (angle === 90) clearInterval(interval);
      }, 100);
      break;
  }
}

// Auto-update slider displays
document.getElementById('servoLeft')?.addEventListener('input', function() {
  document.getElementById('servoLeftValue').textContent = this.value;
});

document.getElementById('servoRight')?.addEventListener('input', function() {
  document.getElementById('servoRightValue').textContent = this.value;
});
```

---

### **Part 3: Update Ground Station Receiver**

**File:** `/sat/firmware/groundstation_receiver.ino`

**Add HTTP endpoint for servo commands:**

```cpp
// Add to server route handlers in setup()

server.on("/servo", HTTP_POST, []() {
  // Parse JSON body
  String body = server.arg("plain");
  
  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, body);
  
  if (error) {
    server.send(400, "text/plain", "Invalid JSON");
    return;
  }
  
  String servo = doc["servo"];      // "left" or "right"
  int angle = doc["angle"];         // 0-180
  
  // Validate
  if (angle < 0 || angle > 180) {
    server.send(400, "text/plain", "Invalid angle (0-180)");
    return;
  }
  
  // Send command via LoRA
  String loraCommand = "SERVO," + servo + "," + String(angle);
  
  LoRa.beginPacket();
  LoRa.print(loraCommand);
  LoRa.endPacket();
  
  Serial.print("Sending servo command: ");
  Serial.println(loraCommand);
  
  // Enable CORS
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.send(200, "application/json", "{\"status\":\"ok\",\"servo\":\"" + servo + "\",\"angle\":" + String(angle) + "}");
});

// Add CORS preflight handler
server.on("/servo", HTTP_OPTIONS, []() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.send(204);
});
```

---

### **Part 4: Update Satellite Transmitter**

**File:** `/sat/firmware/cubesat_transmitter.ino`

**Add command receiving in loop():**

```cpp
// Add to loop() BEFORE transmitTelemetry()

void loop() {
  // Read all sensors
  readSensors();
  
  // Update GPS data
  updateGPS();
  
  // ★ NEW: Check for incoming LoRA commands
  checkLoRACommands();
  
  // Transmit via LoRA
  transmitTelemetry();
  
  // Status blink
  digitalWrite(LED_STATUS, !digitalRead(LED_STATUS));
  
  // Transmit every 1 second
  delay(1000);
}

// ═══════════════════════════════════════════════════════════════
// LORA COMMAND RECEIVER (Bidirectional)
// ═══════════════════════════════════════════════════════════════

void checkLoRACommands() {
  int packetSize = LoRa.parsePacket();
  
  if (packetSize) {
    String command = "";
    
    // Read incoming packet
    while (LoRa.available()) {
      command += (char)LoRa.read();
    }
    
    Serial.print("📥 Command received: ");
    Serial.println(command);
    
    // Parse command: "SERVO,left,90"
    if (command.startsWith("SERVO,")) {
      parseServoCommand(command);
    }
  }
}

void parseServoCommand(String command) {
  // Expected format: "SERVO,left,90" or "SERVO,right,135"
  int firstComma = command.indexOf(',');
  int secondComma = command.indexOf(',', firstComma + 1);
  
  if (firstComma == -1 || secondComma == -1) {
    Serial.println("⚠️ Invalid servo command format");
    return;
  }
  
  String servo = command.substring(firstComma + 1, secondComma);
  int angle = command.substring(secondComma + 1).toInt();
  
  // Validate angle
  if (angle < 0 || angle > 180) {
    Serial.println("⚠️ Invalid servo angle (must be 0-180)");
    return;
  }
  
  // Apply command
  if (servo == "left") {
    servoLeft.write(angle);
    Serial.print("✓ Left servo → ");
    Serial.print(angle);
    Serial.println("°");
  } 
  else if (servo == "right") {
    servoRight.write(angle);
    Serial.print("✓ Right servo → ");
    Serial.print(angle);
    Serial.println("°");
  } 
  else {
    Serial.println("⚠️ Unknown servo: " + servo);
  }
}
```

---

## 🔄 Complete Data Flow

```
1. User moves slider in dashboard
   └─> JavaScript: updateServo('left', 135)

2. HTTP POST to ground station
   └─> POST http://192.168.4.1/servo
       Body: {"servo":"left","angle":135}

3. Ground station receives POST
   └─> Sends LoRA packet: "SERVO,left,135"

4. Satellite receives LoRA
   └─> Parses command
       └─> servoLeft.write(135)

5. Servo physically moves to 135°
```

---

## 🎯 Testing Procedure

### **1. Upload Updated Code**

```
1. Upload groundstation_receiver.ino (with /servo endpoint)
2. Upload cubesat_transmitter.ino (with checkLoRACommands)
3. Both boards powered on
```

### **2. Connect to Dashboard**

```
1. WiFi → CubeSat_GroundStation
2. Browser → http://192.168.4.1
3. Scroll to "Servo Control" section
```

### **3. Test Servo Control**

```
1. Move left slider → Servo should move
2. Move right slider → Servo should move
3. Click "Center" → Both servos to 90°
4. Click "Test Sweep" → Automated sweep test
```

### **4. Monitor Serial**

**Ground station:**
```
Sending servo command: SERVO,left,135
```

**Satellite:**
```
📥 Command received: SERVO,left,135
✓ Left servo → 135°
```

---

## 🛡️ Safety Features

### **Add to transmitter for safety:**

```cpp
// In parseServoCommand(), add limits:

// Constrain to safe range (prevent mechanical damage)
angle = constrain(angle, 45, 135);  // Limit to ±45° from center

// Rate limiting (prevent rapid commands)
static unsigned long lastServoCommand = 0;
if (millis() - lastServoCommand < 100) {
  Serial.println("⚠️ Command rate limit (100ms)");
  return;
}
lastServoCommand = millis();

// Emergency stop
if (telemetry.temperature > 60.0) {
  Serial.println("🔴 EMERGENCY: Temperature too high, servos disabled!");
  servoLeft.write(90);
  servoRight.write(90);
  return;
}
```

---

## 📊 Dashboard Preview

```
╔══════════════════════════════════════╗
║  🎮 Servo Control (TVC)              ║
╠══════════════════════════════════════╣
║                                      ║
║  Left Servo: 135°                    ║
║  [●━━━━━━━━━━━━━━━━━━━━━━━━━] [Center] ║
║                                      ║
║  Right Servo: 90°                    ║
║  [━━━━━━━━━●━━━━━━━━━━━━━━] [Center] ║
║                                      ║
║  [Test Sweep] [Neutral (90°)]        ║
║  [Max Left]   [Max Right]            ║
╚══════════════════════════════════════╝
```

---

## ✅ Implementation Checklist

**Dashboard:**
- [ ] Add servo control HTML to index.html
- [ ] Add CSS styling for controls
- [ ] Add JavaScript functions in main.js

**Ground Station:**
- [ ] Add `/servo` POST endpoint
- [ ] Add CORS headers
- [ ] Send commands via LoRA

**Satellite:**
- [ ] Add `checkLoRACommands()` function
- [ ] Add `parseServoCommand()` function
- [ ] Call in loop() before transmit

**Testing:**
- [ ] Upload both firmwares
- [ ] Dashboard shows servo controls
- [ ] Sliders move servos physically
- [ ] Serial shows commands
- [ ] Safety limits working

---

**Your dashboard will have full servo control! 🎮⚙️**

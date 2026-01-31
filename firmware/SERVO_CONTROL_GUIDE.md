# Servo Control Guide - CubeSat TVC

## ✅ Servos Added to Transmitter!

**Your code now includes:**
- ✓ ESP32Servo library
- ✓ Left servo (GPIO 25)
- ✓ Right servo (GPIO 26)
- ✓ Auto-initialization to 90° (center)

---

## 🔌 Servo Wiring

**Each servo has 3 wires:**

```
Servo Left                  Servo Right
┌─────────┐                ┌─────────┐
│ Orange  │ Signal         │ Orange  │ Signal
│ Red     │ VCC (5V)       │ Red     │ VCC (5V)
│ Brown   │ GND            │ Brown   │ GND
└─────────┘                └─────────┘
     │                          │
     ├─ GPIO 25                ├─ GPIO 26
     ├─ External 5V            ├─ External 5V
     └─ Common GND            └─ Common GND
```

**⚠️ CRITICAL: Servos need EXTERNAL 5V power!**

```
External 5V Regulator (LM7805 or Buck Converter)
         │
         ├───► Servo Left VCC (Red)
         ├───► Servo Right VCC (Red)
         │
        GND ──► Servo Left GND (Brown)
              ──► Servo Right GND (Brown)
              ──► ESP32 GND (MUST BE COMMON!)

ESP32 Signal:
  GPIO 25 ───► Servo Left Signal (Orange)
  GPIO 26 ───► Servo Right Signal (Orange)
```

---

## 💻 Current Servo Code

**In your transmitter:**

```cpp
// Pin definitions
#define PIN_SERVO_LEFT 25
#define PIN_SERVO_RIGHT 26

// Servo objects
Servo servoLeft;
Servo servoRight;

// In setup():
servoLeft.attach(PIN_SERVO_LEFT);
servoRight.attach(PIN_SERVO_RIGHT);
servoLeft.write(90);  // Center position (0-180°)
servoRight.write(90); // Center position
```

**Currently:** Servos stay at 90° (neutral/center position)

---

## 🎮 Servo Control Options

### **Option 1: Test Sweep (Add to loop)**

```cpp
// Add to loop() for testing:
static unsigned long lastServoUpdate = 0;
static int servoAngle = 0;
static int servoDirection = 1;

if (millis() - lastServoUpdate > 20) {
  servoAngle += servoDirection;
  
  if (servoAngle >= 180) servoDirection = -1;
  if (servoAngle <= 0) servoDirection = 1;
  
  servoLeft.write(servoAngle);
  servoRight.write(180 - servoAngle); // Mirror
  
  lastServoUpdate = millis();
}
```

**Result:** Servos sweep back and forth for testing

### **Option 2: Tilt Based on Accelerometer**

```cpp
// In loop(), after readSensors():
// Use accelerometer to control TVC
float tiltX = telemetry.accel_x;
float tiltY = telemetry.accel_y;

// Map tilt to servo angle (0-180°)
int servoLeftAngle = map(tiltX * 100, -100, 100, 0, 180);
int servoRightAngle = map(tiltY * 100, -100, 100, 0, 180);

// Constrain to safe range
servoLeftAngle = constrain(servoLeftAngle, 45, 135);
servoRightAngle = constrain(servoRightAngle, 45, 135);

servoLeft.write(servoLeftAngle);
servoRight.write(servoRightAngle);
```

**Result:** Servos automatically stabilize based on tilt

### **Option 3: Manual Control via LoRa Commands**

**Requires bidirectional LoRa (receiver sends commands back)**

```cpp
// In loop(), check for incoming commands:
int packetSize = LoRa.parsePacket();
if (packetSize) {
  String command = "";
  while (LoRa.available()) {
    command += (char)LoRa.read();
  }
  
  // Parse command: "S,L,90" = Set Left servo to 90°
  if (command.startsWith("S,L,")) {
    int angle = command.substring(4).toInt();
    servoLeft.write(constrain(angle, 0, 180));
  }
  else if (command.startsWith("S,R,")) {
    int angle = command.substring(4).toInt();
    servoRight.write(constrain(angle, 0, 180));
  }
}
```

**Result:** Ground station can control servos remotely

---

## 🔧 Servo Position Reference

**Servo angle range: 0° to 180°**

```
0°     45°    90°    135°   180°
│      │      │      │      │
├──────┼──────┼──────┼──────┤
Full   Slight Center Slight Full
Left   Left          Right  Right

For TVC (Thrust Vector Control):
  90° = Neutral (thrust straight)
  45° = Max left deflection
 135° = Max right deflection
```

---

## 📊 Servo Power Requirements

**Per servo:**
- Idle: ~10mA
- Moving: ~100-200mA
- Stall (blocked): ~500mA+

**2 servos:** ~200-400mA moving (peaks to 1A if stalled!)

**⚠️ ESP32 5V pin can only supply ~500mA total!**
- Cannot power 2 servos from ESP32
- **MUST use external 5V regulator** (1-2A capable)

---

## 🎯 Quick Test Procedure

### **1. Wire Servos**
```
1. Connect servo signal wires:
   Left Orange → GPIO 25
   Right Orange → GPIO 26

2. Connect external 5V:
   5V regulator → Both servo VCC (Red)
   
3. Common ground:
   5V regulator GND → Servos GND (Brown) → ESP32 GND
```

### **2. Upload Code**
```
Upload cubesat_transmitter.ino
(Servos will auto-center to 90°)
```

### **3. Serial Monitor**
```
Should see:
✓ Servos initialized (centered at 90°)
```

### **4. Manual Test**
```
Add to loop():
  servoLeft.write(45);   // Move left
  delay(1000);
  servoLeft.write(135);  // Move right
  delay(1000);
  servoLeft.write(90);   // Center
  delay(1000);
```

**Watch servo sweep left-center-right!**

---

## ✅ Servo Checklist

**Hardware:**
- [ ] 2× servos (SG90 or similar)
- [ ] External 5V regulator (LM7805 or buck)
- [ ] Signal wires to GPIO 25, 26
- [ ] Common ground connected

**Software:**
- [x] ESP32Servo library included
- [x] Servos defined (PIN_SERVO_LEFT/RIGHT)
- [x] Servos initialized in setup()
- [x] Centered to 90° on boot

**Power:**
- [ ] 5V regulator connected
- [ ] NOT powered from ESP32 5V pin
- [ ] Common ground verified

---

**Your servos are ready! Add control logic in loop() or test with manual commands!** 🎮⚙️

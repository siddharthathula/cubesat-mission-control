# ✅ CORRECTED Pin Assignments - CubeSat Transmitter

## ⚠️ Pin Conflict Fixed!

**Issue:** GPIO 26 was assigned to both LoRA IRQ and Right Servo  
**Fix:** Right Servo moved to GPIO 4 ✓

---

## 📌 Complete Pin Map (Corrected)

### **LoRA SX1278 (433MHz)**
| Function | GPIO | Notes |
|----------|------|-------|
| MOSI | 27 | SPI data out |
| MISO | 19 | SPI data in |
| SCK | 5 | SPI clock |
| CS (NSS) | 18 | Chip select |
| RST | 14 | Reset |
| **IRQ (DIO0)** | **26** | **Interrupt (reserved!)** |

---

### **I2C Sensors (Shared Bus)**
| Function | GPIO | Sensors |
|----------|------|---------|
| SDA | 21 | MPU6050, BMP280, TCS34725, BH1750 |
| SCL | 22 | All I2C devices |

**I2C Addresses:**
- MPU6050: 0x68
- BMP280: 0x76 or 0x77
- TCS34725: 0x29
- BH1750: 0x23

---

### **GPS NEO-6M (UART2)**
| Function | GPIO | Connection |
|----------|------|------------|
| ESP32 RX | 16 | GPS TX |
| ESP32 TX | 17 | GPS RX |

---

### **Analog Sensors (ADC)**
| Sensor | GPIO | Voltage Divider |
|--------|------|-----------------|
| MQ135 (Air Quality) | 34 | Direct (3.3V output) |
| MQ7 (CO) | 35 | Direct (3.3V output) |
| Solar Panel | 32 | 100kΩ + 10kΩ (10:1 for 28V) |
| Battery | 33 | 20kΩ + 10kΩ (3:1 for 8V) |

---

### **Digital Sensors**
| Sensor | GPIO | Type |
|--------|------|------|
| PIR (Motion) | 13 | Input |
| Flame Detector | 12 | Input |

---

### **Outputs**
| Device | GPIO | Notes |
|--------|------|-------|
| Buzzer | 15 | Active buzzer |
| Status LED | 2 | Built-in LED |

---

### **Servos (TVC)** ✨ CORRECTED
| Servo | GPIO | Notes |
|-------|------|-------|
| **Left Servo** | **25** | SG90 or similar |
| **Right Servo** | **4** | ✅ **Fixed from 26!** |

**External 5V required for both servos!**

---

## 🔌 Wiring Summary

```
SERVO CONNECTIONS (CORRECTED):
┌─────────────────────────────────────┐
│ Left Servo (SG90)                   │
│   Orange → GPIO 25                  │
│   Red    → External 5V              │
│   Brown  → GND                      │
└─────────────────────────────────────┘

┌─────────────────────────────────────┐
│ Right Servo (SG90)                  │
│   Orange → GPIO 4  ✅ CORRECTED!    │
│   Red    → External 5V              │
│   Brown  → GND                      │
└─────────────────────────────────────┘

LORA SX1278:
┌─────────────────────────────────────┐
│ MOSI → GPIO 27                      │
│ MISO → GPIO 19                      │
│ SCK  → GPIO 5                       │
│ CS   → GPIO 18                      │
│ RST  → GPIO 14                      │
│ DIO0 → GPIO 26  ⚠️ Reserved!        │
│ VCC  → 3.3V                         │
│ GND  → GND                          │
└─────────────────────────────────────┘
```

---

## ⚡ Available GPIOs (Not Used)

**If you need more pins:**
- GPIO 0 (avoid - boot mode)
- GPIO 23 ✓ (good choice)
- GPIO 36, 39 (input only)

---

## 🎯 Pin Conflict Resolution

**Problem:**
```
GPIO 26 assigned to:
  ✗ LoRA IRQ (DIO0)
  ✗ Right Servo (conflict!)
```

**Solution:**
```
GPIO 26 → LoRA IRQ only
GPIO 4  → Right Servo ✓
```

---

## ✅ Updated Code

**In `cubesat_transmitter.ino`:**
```cpp
// CORRECTED servo pins
#define PIN_SERVO_LEFT 25
#define PIN_SERVO_RIGHT 4   // Changed from 26
```

**No other changes needed!** Servo code automatically uses the new pin.

---

## 📊 Pin Usage Table

| GPIO | Used By | Direction |
|------|---------|-----------|
| 2 | Status LED | Output |
| **4** | **Right Servo** | **Output ✅ NEW** |
| 5 | LoRA SCK | Output |
| 12 | Flame Sensor | Input |
| 13 | PIR Sensor | Input |
| 14 | LoRA RST | Output |
| 15 | Buzzer | Output |
| 16 | GPS UART RX | Input |
| 17 | GPS UART TX | Output |
| 18 | LoRA CS | Output |
| 19 | LoRA MISO | Input |
| 21 | I2C SDA | Bidirectional |
| 22 | I2C SCL | Output |
| 25 | Left Servo | Output |
| **26** | **LoRA IRQ** | **Input (reserved)** |
| 27 | LoRA MOSI | Output |
| 32 | Solar ADC | Input |
| 33 | Battery ADC | Input |
| 34 | MQ135 ADC | Input |
| 35 | MQ7 ADC | Input |

---

**Conflict resolved! GPIO 4 is now used for right servo! ✅**

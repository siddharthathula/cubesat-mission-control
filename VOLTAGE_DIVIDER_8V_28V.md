# Voltage Divider Calculator - 8V Battery + 28V Solar

## ⚡ Your Actual Configuration

**Battery:** 2× 3.7V cells in **SERIES** = 7.4V nominal (6.0V - 8.4V range)  
**Solar:** 4× 6.5V panels in **SERIES** = 26V nominal (0V - 28V range)

**Problem:** ESP32 ADC can only handle **0-3.3V max**!

---

## 🔬 Voltage Divider Calculations

### **Battery (8.4V max)**

**Required divider ratio:**
```
8.4V / 3.3V = 2.55:1 minimum
Safe design: 3:1 ratio (allows up to 9.9V)
```

**Resistor Selection:**
```
Option 1: 20kΩ + 10kΩ (3:1 ratio)
Option 2: 30kΩ + 15kΩ (3:1 ratio)
Option 3: 22kΩ + 11kΩ (3:1 ratio) ← RECOMMENDED
```

**Circuit:**
```
Battery (+) 8.4V ──┬── R1 (22kΩ) ──┬── GPIO 33
                   │                │
                   │               R2 (11kΩ)
                   │                │
                  GND              GND

Voltage at GPIO = 8.4V × (11k / 33k) = 2.8V ✓ Safe!
```

### **Solar Panel (28V max)**

**Required divider ratio:**
```
28V / 3.3V = 8.48:1 minimum
Safe design: 10:1 ratio (allows up to 33V)
```

**Resistor Selection:**
```
Option 1: 90kΩ + 10kΩ (10:1 ratio)
Option 2: 45kΩ + 5kΩ (10:1 ratio)
Option 3: 27kΩ + 3kΩ (10:1 ratio) ← RECOMMENDED
```

**Circuit:**
```
Solar (+) 28V ──┬── R1 (27kΩ) ──┬── GPIO 32
                │                │
                │               R2 (3kΩ or 3.3kΩ)
                │                │
               GND              GND

Voltage at GPIO = 28V × (3k / 30k) = 2.8V ✓ Safe!
```

---

## 🔌 Complete Wiring Diagram

```
                    POWER MONITORING CIRCUIT
                    
SOLAR PANELS (SERIES)                BATTERY PACK (SERIES)
┌──────┬──────┬──────┬──────┐      ┌──────┬──────┐
│  1   │  2   │  3   │  4   │      │ Cell │ Cell │
│6.5V  │6.5V  │6.5V  │6.5V  │      │ 3.7V │ 3.7V │
└──┬───┴──┬───┴──┬───┴──┬───┘      └──┬───┴──┬───┘
   │      │      │      │              │      │
   ├──────┴──────┴──────┤              └──────┤
   │                    │                     │
Solar (+)            Solar (-)            Battery (+)
  28V                  GND                   8V
   │                                          │
   ├── 27kΩ ────┬─────────────────────── 22kΩ ──┬───
   │            │                        │       │
   │          3.3kΩ                      │     11kΩ
   │            │                        │       │
   │           GND                       │      GND
   │                                     │
   ├─────► GPIO 32 (2.8V)               └─────► GPIO 33 (2.8V)
   │         Solar voltage reading              Battery voltage reading
   │
ESP32
```

---

## 🛒 Shopping List - Resistors

### **For Battery (22kΩ + 11kΩ)**

**Option A: Exact values (harder to find)**
- 1× 22kΩ resistor (red-red-orange-gold)
- 1× 11kΩ resistor (brown-brown-orange-gold)

**Option B: Common values (easier, close enough)**
- 1× 22kΩ resistor
- 2× 10kΩ resistors in series = 20kΩ (close to 22kΩ)
- Actually use: **20kΩ + 10kΩ** gives 3:1 ratio ✓

### **For Solar (27kΩ + 3kΩ)**

**Option A: Exact 10:1 ratio**
- 1× 27kΩ resistor (red-violet-orange-gold)
- 1× 3kΩ or 3.3kΩ resistor (orange-black-red-gold)

**Option B: Using common values (90kΩ + 10kΩ)**
- 1× 90kΩ resistor (white-black-orange-gold)
- 1× 10kΩ resistor (brown-black-orange-gold)
- This is 10:1 ratio and very common!

**⭐ RECOMMENDED BUILD:**
```
Battery divider: 20kΩ + 10kΩ (easier to find)
Solar divider: 90kΩ + 10kΩ (very common)
```

---

## 💻 Updated Arduino Code

### **For cubesat_transmitter.ino**

**Replace the voltage reading section:**

```cpp
// Update voltage divider ratios for your configuration
float readVoltageWithDivider(int pin, float dividerRatio) {
  // Take multiple samples for accuracy
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(pin);
    delayMicroseconds(100);
  }
  
  // Average ADC value
  float adcValue = sum / 10.0;
  
  // Convert to voltage (ESP32 ADC: 0-4095 = 0-3.3V)
  float voltageAtPin = (adcValue / 4095.0) * 3.3;
  
  // Apply voltage divider ratio
  float actualVoltage = voltageAtPin * dividerRatio;
  
  return actualVoltage;
}

void readSensors() {
  // ... other sensor readings ...
  
  // Power Monitoring with NEW voltage dividers
  telemetry.voltage_solar = readVoltageWithDivider(PIN_SOLAR, 10.0);  // 90k+10k = 10:1 for 28V solar
  telemetry.voltage_bat = readVoltageWithDivider(PIN_BATTERY, 3.0);   // 20k+10k = 3:1 for 8V battery
  
  // ... rest of code ...
}
```

**Key changes:**
- Solar divider ratio: `2.5` → `10.0` (for 28V)
- Battery divider ratio: `2.0` → `3.0` (for 8V)

---

## 📊 Voltage Ranges

### **Battery (2S Li-ion: 2× 3.7V series)**

| State | Voltage | At GPIO 33 | Status |
|-------|---------|------------|--------|
| Fully charged | 8.4V | 2.8V | 100% ✓ |
| Nominal | 7.4V | 2.47V | 50% |
| Low | 7.0V | 2.33V | 20% ⚠️ |
| Critical | 6.6V | 2.2V | 5% 🔴 |
| Dead | 6.0V | 2.0V | 0% |

**⚠️ Never discharge below 6.0V (3.0V per cell)!**

### **Solar Panel (4S: 4× 6.5V series)**

| Condition | Voltage | At GPIO 32 |
|-----------|---------|------------|
| Darkness | 0V | 0V |
| Indoor | 4-6V | 0.4-0.6V |
| Cloudy | 12-18V | 1.2-1.8V |
| Bright sun | 24-28V | 2.4-2.8V |

---

## 🔧 Assembly Instructions

### **Step 1: Build Battery Divider (20kΩ + 10kΩ)**

```
1. Battery (+) wire
2. Solder to one end of 20kΩ resistor
3. Other end of 20kΩ to junction point
4. From junction: one wire to GPIO 33
5. From junction: one end of 10kΩ resistor
6. Other end of 10kΩ to GND
```

**Visual:**
```
[Battery +] ═══ [20kΩ resistor] ═══╦═══ [GPIO 33]
                                   ║
                              [10kΩ resistor]
                                   ║
                                  GND
```

### **Step 2: Build Solar Divider (90kΩ + 10kΩ)**

```
1. Solar (+) wire
2. Solder to one end of 90kΩ resistor
3. Other end of 90kΩ to junction point
4. From junction: one wire to GPIO 32
5. From junction: one end of 10kΩ resistor
6. Other end of 10kΩ to GND
```

**Visual:**
```
[Solar +] ═══ [90kΩ resistor] ═══╦═══ [GPIO 32]
                                 ║
                            [10kΩ resistor]
                                 ║
                                GND
```

### **Step 3: Test With Multimeter**

**Before connecting to ESP32:**

```
1. Measure actual battery voltage with multimeter
   Example: 7.8V

2. Measure voltage at junction point (where GPIO will connect)
   Should be: 7.8V / 3 = 2.6V ✓

3. Measure actual solar voltage
   Example: 25V

4. Measure voltage at junction point
   Should be: 25V / 10 = 2.5V ✓

5. If measurements correct, connect to ESP32!
```

---

## 🧮 Verification Calculations

### **Battery Test (Example: 7.8V actual)**

```
Step 1: Voltage at GPIO 33
  = 7.8V × (10k / (20k + 10k))
  = 7.8V × (10k / 30k)
  = 7.8V × 0.333
  = 2.6V ✓ Safe for ESP32!

Step 2: ESP32 reads ADC
  ADC = (2.6V / 3.3V) × 4095
      = 0.788 × 4095
      = 3227

Step 3: Code converts back
  voltageAtPin = (3227 / 4095) × 3.3 = 2.6V
  actualVoltage = 2.6V × 3.0 = 7.8V ✓ Correct!
```

### **Solar Test (Example: 26V actual)**

```
Step 1: Voltage at GPIO 32
  = 26V × (10k / (90k + 10k))
  = 26V × (10k / 100k)
  = 26V × 0.1
  = 2.6V ✓ Safe!

Step 2: ESP32 reads ADC
  ADC = (2.6V / 3.3V) × 4095
      = 3227

Step 3: Code converts back
  voltageAtPin = 2.6V
  actualVoltage = 2.6V × 10.0 = 26V ✓ Correct!
```

---

## ⚠️ Safety Warnings

### **High Voltage Caution**

**28V can cause:**
- Component damage if GPIO pin touched directly
- Short circuit sparks
- ESP32 destruction

**Safety rules:**
- ✅ Always use voltage divider
- ✅ Test with multimeter first
- ✅ Never connect 28V directly to GPIO!
- ✅ Use heat shrink on exposed connections
- ✅ Double-check polarity before power on

### **Testing Procedure**

```
1. Build voltage divider on breadboard
2. Connect solar panel to divider input
3. Measure voltage at junction with multimeter
4. Verify < 3.3V
5. Only then connect to ESP32
```

---

## 🎯 Quick Reference Card

**Your Configuration:**
```
Battery: 2S (series) = 8V max
Solar: 4S (series) = 28V max

Battery Divider: 20kΩ + 10kΩ → 3:1 ratio
Solar Divider: 90kΩ + 10kΩ → 10:1 ratio

Code:
  readVoltageWithDivider(PIN_SOLAR, 10.0);
  readVoltageWithDivider(PIN_BATTERY, 3.0);
```

**Resistor Color Codes:**
- 20kΩ: Red-Black-Orange-Gold
- 10kΩ: Brown-Black-Orange-Gold
- 90kΩ: White-Black-Orange-Gold

**Max Safe Voltages:**
- Battery divider: 9.9V (3 × 3.3V)
- Solar divider: 33V (10 × 3.3V)

---

**Your high-voltage dividers are ready! Test carefully! ⚡🔋**

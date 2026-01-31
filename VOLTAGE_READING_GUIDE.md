# Solar Panel & Battery Configuration Guide - Your Specific Setup

## 🔋 Your Power System

**Solar Panels:** 4x panels @ 6.5V each  
**Battery Pack:** 2x 3.7V Li-ion cells  

---

## ⚡ Battery Configuration Options

### Option A: Series (Recommended for Higher Power)

```
Cell 1 (+) ─────┬──── Pack (+) = 7.4V
                │
Cell 1 (-) ──┬──┘
             │
Cell 2 (+) ──┘
             │
Cell 2 (-) ─────┴──── Pack (-) = 0V (GND)

Total Voltage: 7.4V (3.7V + 3.7V)
Capacity: Same as single cell (e.g., 2000mAh)
```

**Characteristics:**
- Voltage: 6.0V - 8.4V (discharged to fully charged)
- More voltage for power-hungry components
- **Needs voltage divider:** 8.4V ÷ 3 = 2.8V (safe for ESP32)

### Option B: Parallel (Recommended for Longer Runtime)

```
Cell 1 (+) ─────┬──── Pack (+) = 3.7V
                │
Cell 2 (+) ─────┘

Cell 1 (-) ─────┬──── Pack (-) = 0V (GND)
                │
Cell 2 (-) ─────┘

Total Voltage: 3.7V (same as single cell)
Capacity: Doubled (e.g., 2000mAh × 2 = 4000mAh)
```

**Characteristics:**
- Voltage: 3.0V - 4.2V (normal Li-ion range)
- Longer runtime (2x capacity)
- **Simpler voltage divider:** 4.2V ÷ 2 = 2.1V (safe for ESP32)

**⭐ Recommendation:** Use **parallel** for CubeSat (simpler, safer, longer runtime)

---

## ☀️ Solar Panel Configuration

### Option 1: All Parallel (RECOMMENDED)

```
Panel 1 (+) ─────┬─── Solar (+) = 6.5V
Panel 2 (+) ─────┤
Panel 3 (+) ─────┤
Panel 4 (+) ─────┘

Panel 1 (-) ─────┬─── Solar (-) = GND
Panel 2 (-) ─────┤
Panel 3 (-) ─────┤
Panel 4 (-) ─────┘

Output: 6.5V @ 4× current
```

**Pros:**
- Safe voltage (6.5V max)
- 4× current capacity (faster charging)
- Works even if one panel is shaded
- Simple voltage divider: 6.5V ÷ 2 = 3.25V

**Cons:**
- Lower voltage (but fine for 3.7V or 7.4V charging)

### Option 2: Series-Parallel (2S2P)

```
Panel 1 (+) ──┬── Panel 2 (+) ──┬─── Solar (+) = 13V
              │                  │
Panel 1 (-) ──┤                  │
              │                  │
Panel 3 (+) ──┘  Panel 4 (+) ───┘

Panel 3 (-) & Panel 4 (-) ───────── Solar (-) = GND

Output: 13V (6.5V × 2) @ 2× current
```

**Pros:**
- Good for 7.4V battery charging
- Balanced voltage and current

**Cons:**
- Higher voltage (needs 3-resistor divider)
- Partial shading affects output more

### Option 3: All Series (NOT RECOMMENDED)

```
Output: 26V (6.5V × 4)
```

**⚠️ Too high for ESP32 system! Avoid this.**

**⭐ Recommendation:** Use **all parallel** (Option 1) - safest and most flexible

---

## 🔌 Complete Wiring Diagram

### Configuration: 4 Parallel Solar + 2 Parallel Batteries

```
                        SOLAR PANELS (PARALLEL)
    ┌──────────┬──────────┬──────────┬──────────┐
    │ Panel 1  │ Panel 2  │ Panel 3  │ Panel 4  │
    │  6.5V    │  6.5V    │  6.5V    │  6.5V    │
    └────┬─────┴────┬─────┴────┬─────┴────┬─────┘
         │          │          │          │
    (+) ─┴──────────┴──────────┴──────────┴─── Solar (+)
                                               │
                                               ├── To Charge Controller
                                               │
    (-) ─┬──────────┬──────────┬──────────┬─── Solar (-) / GND
         │          │          │          │
         
                        BATTERY PACK (PARALLEL)
    ┌──────────┬──────────┐
    │ Cell 1   │ Cell 2   │
    │  3.7V    │  3.7V    │
    │ 2000mAh  │ 2000mAh  │
    └────┬─────┴────┬─────┘
         │          │
    (+) ─┴──────────┴─── Battery (+) = 3.7V
                         │
                         ├── To ESP32 VIN / Buck Converter
                         │
    (-) ─┬──────────┬─── Battery (-) / GND
         │          │
```

---

## 🛡️ Voltage Divider Calculations

### For Solar Panel (6.5V max)

**Circuit:**
```
Solar (+) 6.5V ──┬── R1 (15kΩ) ──┬── GPIO 32
                 │                 │
                 │                R2 (10kΩ)
                 │                 │
                GND               GND

Voltage at GPIO = 6.5V × (10k / 25k) = 2.6V ✓ Safe!
```

**Resistor values:**
- R1 = 15kΩ
- R2 = 10kΩ
- Ratio: 2.5:1 divider

**Maximum input:** 8.25V (safely divided to 3.3V)

### For Battery (4.2V max if parallel)

**Circuit:**
```
Battery (+) 4.2V ──┬── R3 (10kΩ) ──┬── GPIO 33
                   │                │
                   │               R4 (10kΩ)
                   │                │
                  GND              GND

Voltage at GPIO = 4.2V × (10k / 20k) = 2.1V ✓ Safe!
```

**Resistor values:**
- R3 = 10kΩ
- R4 = 10kΩ
- Ratio: 2:1 divider

**Maximum input:** 6.6V (safely divided to 3.3V)

### If Using Series Battery (7.4V)

**Circuit:**
```
Battery (+) 8.4V ──┬── R3 (20kΩ) ──┬── GPIO 33
                   │                │
                   │               R4 (10kΩ)
                   │                │
                  GND              GND

Voltage at GPIO = 8.4V × (10k / 30k) = 2.8V ✓ Safe!
```

**Resistor values:**
- R3 = 20kΩ  
- R4 = 10kΩ  
- Ratio: 3:1 divider

---

## 💻 Updated Arduino Code

### For 4 Parallel Solar + 2 Parallel Battery

```cpp
// ═══════════════════════════════════════════════════════════
// VOLTAGE MONITORING - 4 Solar Panels + 2-Cell Battery
// ═══════════════════════════════════════════════════════════

#define PIN_SOLAR_VOLTAGE   32  // ADC1_CH4
#define PIN_BATTERY_VOLTAGE 33  // ADC1_CH5

// Voltage divider for Solar (15kΩ + 10kΩ = 2.5:1)
#define SOLAR_R1 15000.0
#define SOLAR_R2 10000.0
#define SOLAR_DIVIDER_RATIO ((SOLAR_R1 + SOLAR_R2) / SOLAR_R2)  // 2.5

// Voltage divider for Battery (10kΩ + 10kΩ = 2:1)
#define BATTERY_R1 10000.0
#define BATTERY_R2 10000.0
#define BATTERY_DIVIDER_RATIO ((BATTERY_R1 + BATTERY_R2) / BATTERY_R2)  // 2.0

#define ADC_MAX 4095.0
#define ADC_VREF 3.3
#define ADC_SAMPLES 20  // More samples for solar (can vary)

// Calibration factors
float solarCalibration = 1.0;
float batteryCalibration = 1.0;

float solarVoltage = 0.0;
float batteryVoltage = 0.0;

void setup() {
  Serial.begin(115200);
  
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  
  pinMode(PIN_SOLAR_VOLTAGE, INPUT);
  pinMode(PIN_BATTERY_VOLTAGE, INPUT);
  
  Serial.println("╔══════════════════════════════════════╗");
  Serial.println("║  CubeSat Power Monitoring System    ║");
  Serial.println("║  4x Solar Panels (6.5V parallel)    ║");
  Serial.println("║  2x Battery Cells (3.7V parallel)   ║");
  Serial.println("╚══════════════════════════════════════╝\n");
}

void loop() {
  // Read voltages
  solarVoltage = readVoltage(PIN_SOLAR_VOLTAGE, SOLAR_DIVIDER_RATIO, solarCalibration);
  batteryVoltage = readVoltage(PIN_BATTERY_VOLTAGE, BATTERY_DIVIDER_RATIO, batteryCalibration);
  
  // Display readings
  Serial.print("☀️ Solar: ");
  Serial.print(solarVoltage, 2);
  Serial.print("V | ");
  
  Serial.print("🔋 Battery: ");
  Serial.print(batteryVoltage, 2);
  Serial.print("V (");
  Serial.print(getBatteryPercentage(batteryVoltage));
  Serial.print("%)");
  
  // Power state
  String state = getPowerStateString(solarVoltage, batteryVoltage);
  Serial.print(" | ");
  Serial.println(state);
  
  // Warnings
  if (batteryVoltage < 3.3) {
    Serial.println("⚠️  BATTERY CRITICAL!");
  }
  if (solarVoltage < 1.0) {
    Serial.println("⚠️  NO SOLAR INPUT!");
  }
  
  delay(1000);
}

// ═══════════════════════════════════════════════════════════
// VOLTAGE READING FUNCTION
// ═══════════════════════════════════════════════════════════

float readVoltage(int pin, float dividerRatio, float calibration) {
  long sum = 0;
  
  for (int i = 0; i < ADC_SAMPLES; i++) {
    sum += analogRead(pin);
    delayMicroseconds(100);
  }
  
  float adcValue = sum / (float)ADC_SAMPLES;
  float voltageAtPin = (adcValue / ADC_MAX) * ADC_VREF;
  float actualVoltage = voltageAtPin * dividerRatio * calibration;
  
  return actualVoltage;
}

// ═══════════════════════════════════════════════════════════
// BATTERY PERCENTAGE (for 3.7V Li-ion)
// ═══════════════════════════════════════════════════════════

int getBatteryPercentage(float voltage) {
  // Li-ion 3.7V discharge curve
  if (voltage >= 4.20) return 100;
  if (voltage >= 4.10) return 95;
  if (voltage >= 4.00) return 85;
  if (voltage >= 3.90) return 75;
  if (voltage >= 3.80) return 60;
  if (voltage >= 3.70) return 45;
  if (voltage >= 3.60) return 30;
  if (voltage >= 3.50) return 20;
  if (voltage >= 3.40) return 10;
  if (voltage >= 3.30) return 5;
  return 0;
}

// ═══════════════════════════════════════════════════════════
// POWER STATE DETECTION
// ═══════════════════════════════════════════════════════════

String getPowerStateString(float solar, float battery) {
  if (solar > 5.0 && battery < 4.15) {
    return "⚡ CHARGING (Solar active)";
  } else if (solar > 5.0) {
    return "☀️ SOLAR POWER (Battery full)";
  } else if (solar > 2.0 && solar <= 5.0) {
    return "🌤️ LOW SOLAR (Cloudy)";
  } else if (battery > 3.5) {
    return "🔋 BATTERY POWER (Good)";
  } else if (battery > 3.3) {
    return "⚠️ BATTERY POWER (Low)";
  } else {
    return "🔴 CRITICAL POWER!";
  }
}
```

---

## 🔋 Charging System (Essential!)

### ⚠️ Important: You Need a Charge Controller!

**Never connect solar directly to battery!** You risk:
- Overcharging (> 4.2V damages cells)
- Over-discharging (< 3.0V kills cells)
- No current limiting (can overheat)

### Recommended Charge Controllers

**Option A: TP4056 Module (Cheap, Simple)**
```
Solar Panels → TP4056 → Battery → ESP32
(6.5V parallel)   ($1)   (3.7V)
```

**Specs:**
- Input: 4-8V (perfect for 6.5V solar!)
- Output: 4.2V regulated
- Current: 1A max (adjustable with resistor)
- **Protection:** Overcharge, over-discharge, short circuit

**Wiring:**
```
Solar (+) ──→ IN+ (TP4056)
Solar (-) ──→ IN- (GND)

Battery (+) ──→ BAT+ (TP4056)
Battery (-) ──→ BAT- (GND)

OUT+ (TP4056) ──→ ESP32 VIN (5V)
OUT- (TP4056) ──→ ESP32 GND

Voltage sensing:
  Solar: Connect divider before TP4056 (raw solar voltage)
  Battery: Connect divider after TP4056 (battery voltage)
```

**Option B: CN3791 Solar Controller (Better)**
```
Features:
- MPPT (Maximum Power Point Tracking)
- Multi-cell support
- Higher current (2A+)
- More expensive (~$5)
```

---

## 📊 Expected Voltage Ranges

### Solar Panel (4× parallel @ 6.5V each)

| Condition | Voltage | Current | Power |
|-----------|---------|---------|-------|
| Full darkness | 0V | 0mA | 0W |
| Indoor light | 1-3V | 10-50mA | 0.05-0.15W |
| Cloudy outdoor | 4-5V | 100-200mA | 0.5-1W |
| Bright sun | 6-6.5V | 400-800mA | 2.5-5W |

**Note:** Voltage stays ~6.5V, current increases with light intensity

### Battery (2× parallel @ 3.7V nominal)

| State | Voltage (per cell) | Pack Voltage | Capacity |
|-------|-------------------|--------------|----------|
| Fully charged | 4.2V | 4.2V | 100% |
| Nominal | 3.7V | 3.7V | 50% |
| Low | 3.5V | 3.5V | 20% |
| Critical | 3.3V | 3.3V | 5% |
| Dead | < 3.0V | < 3.0V | 0% |

**Total capacity:** 2× single cell (e.g., 2000mAh × 2 = 4000mAh)

---

## 🛠️ Shopping List

### Resistors for Voltage Dividers
- 2× **15kΩ** resistors (solar divider)
- 4× **10kΩ** resistors (solar + battery dividers)
- Or buy resistor kit (has all values)

### Charge Controller
- 1× **TP4056** module with protection ($1-2)
- Or 1× **CN3791** solar MPPT module ($5-8)

### Optional Components
- 2× **0.1µF ceramic capacitors** (noise filtering)
- 1× **Schottky diode** (5A, 40V) - reverse polarity protection
- **Terminal blocks** for easy connections
- **Heat shrink tubing**

---

## ⚡ Power Budget Analysis

### ESP32 CubeSat System

| Component | Current Draw |
|-----------|--------------|
| ESP32 (active) | 160-260mA |
| LoRA TX | 120mA (peak) |
| GPS | 45mA |
| I2C Sensors | 20mA |
| MQ135/MQ7 | 300mA |
| **Total Average** | **~400mA** |
| **Peak** | **~700mA** |

### Runtime Calculation

**With 4000mAh battery pack:**
```
Runtime = 4000mAh / 400mA = 10 hours
```

**Solar charging time (full sun):**
```
Charging current = 500mA (TP4056 limit)
Time to charge = 4000mAh / 500mA = 8 hours
```

**Best case:** Continuous operation with solar panels providing power during day!

---

## ✅ Final Wiring Checklist

**Solar Panels:**
- [ ] All 4 panels connected in parallel
- [ ] Red wires (+) all connected together
- [ ] Black wires (-) all connected together
- [ ] Voltage measured: ~6-6.5V in sunlight
- [ ] Polarity correct (+ to +, - to -)

**Batteries:**
- [ ] 2 cells connected in parallel
- [ ] Positive terminals together
- [ ] Negative terminals together
- [ ] Voltage measured: 3.7-4.2V
- [ ] **Never reverse polarity!**

**Charge Controller:**
- [ ] Solar → IN+ / IN-
- [ ] Battery → BAT+ / BAT-
- [ ] Load (ESP32) → OUT+ / OUT-
- [ ] LED indicators working

**Voltage Dividers:**
- [ ] Solar divider: 15kΩ + 10kΩ → GPIO 32
- [ ] Battery divider: 10kΩ + 10kΩ → GPIO 33
- [ ] All grounds connected (common GND)
- [ ] Code reads reasonable values

**Testing:**
- [ ] Serial monitor shows voltages
- [ ] Solar varies with light (0-6.5V)
- [ ] Battery in range (3.3-4.2V)
- [ ] No smoke or overheating!

---

**Your 4-panel solar + 2-cell battery system is ready! ☀️🔋**

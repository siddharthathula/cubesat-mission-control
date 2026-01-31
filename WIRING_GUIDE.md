# CubeSat Complete Wiring Guide - All Sensors & Servos

## 📋 Complete Parts List

### Microcontrollers
- **2x ESP32 DevKit** (Satellite + Ground Station)

### Communication
- **2x LoRA SX1278 433MHz modules**

### Sensors (12 Total)
1. **MPU6050** - 6-axis IMU (I2C)
2. **BMP280** - Temperature/Pressure/Altitude (I2C)
3. **TCS34725** - RGB Color Sensor (I2C)
4. **BH1750** - Ambient Light Sensor (I2C)
5. **NEO-6M GPS** - GPS Module (UART)
6. **MQ135** - Air Quality Sensor (Analog)
7. **MQ7** - CO Sensor (Analog)
8. **PIR** - Motion Sensor (Digital)
9. **Flame Sensor** (Digital)
10. **Solar Panel** - Voltage monitor (Analog via divider)
11. **Battery** - Voltage monitor (Analog via divider)
12. **Buzzer** - Alert system (Digital Output)

### Propulsion Components (Optional)
- **2x Servo Motors** - TVC (Thrust Vector Control)
- **3x N-Channel MOSFETs** - High voltage generator + thrusters
- **1x 5V Power Supply** - For servos (LM7805 or DC-DC converter)

---

## 🛰️ SATELLITE ESP32 - Complete Wiring

### Power Supply
```
External Power Source
├─ 5V → ESP32 VIN (or USB)
├─ 3.3V → I2C Sensors VCC
├─ 5V → GPS VCC, Servo Power
└─ GND → Common Ground (VERY IMPORTANT!)
```

### I2C Bus (Shared: SDA=GPIO21, SCL=GPIO22)
```
ESP32 I2C BUS
├─ GPIO 21 (SDA) ──┬── MPU6050 SDA
│                  ├── BMP280 SDA
│                  ├── TCS34725 SDA
│                  └── BH1750 SDA
│
├─ GPIO 22 (SCL) ──┬── MPU6050 SCL
│                  ├── BMP280 SCL
│                  ├── TCS34725 SCL
│                  └── BH1750 SCL
│
└─ 3.3V ───────────┬── All I2C sensors VCC
                   │
                  GND ──── All I2C sensors GND
```

**⚠️ IMPORTANT:** All I2C devices share the same SDA/SCL bus!

### Pin Assignment Table - Satellite ESP32

| Component | Type | ESP32 Pin | Notes |
|-----------|------|-----------|-------|
| **LoRA SX1278** | | | |
| MOSI | SPI | GPIO 27 | Master Out Slave In |
| MISO | SPI | GPIO 19 | Master In Slave Out |
| SCK | SPI | GPIO 5 | Clock |
| CS | SPI | GPIO 18 | Chip Select |
| RST | Digital | GPIO 14 | Reset |
| DIO0 (IRQ) | Digital | GPIO 26 | Interrupt |
| VCC | Power | 3.3V | |
| GND | Power | GND | |
| **MPU6050 IMU** | | | |
| SDA | I2C | GPIO 21 | Shared I2C |
| SCL | I2C | GPIO 22 | Shared I2C |
| VCC | Power | 3.3V | |
| GND | Power | GND | |
| **BMP280** | | | |
| SDA | I2C | GPIO 21 | Shared I2C |
| SCL | I2C | GPIO 22 | Shared I2C |
| VCC | Power | 3.3V | |
| GND | Power | GND | |
| **TCS34725** | | | |
| SDA | I2C | GPIO 21 | Shared I2C |
| SCL | I2C | GPIO 22 | Shared I2C |
| LED | - | Not connected | Optional |
| VCC | Power | 3.3V | |
| GND | Power | GND | |
| **BH1750** | | | ✨ NEW! |
| SDA | I2C | GPIO 21 | Shared I2C |
| SCL | I2C | GPIO 22 | Shared I2C |
| ADDR | - | GND or NC | For address 0x23 |
| VCC | Power | 3.3V | |
| GND | Power | GND | |
| **NEO-6M GPS** | | | |
| TX | UART | GPIO 16 (RX2) | GPS → ESP32 |
| RX | UART | GPIO 17 (TX2) | ESP32 → GPS |
| VCC | Power | 5V | Needs 5V! |
| GND | Power | GND | |
| **MQ135 Air Quality** | | | |
| AOUT | Analog | GPIO 34 | ADC1_CH6 |
| VCC | Power | 5V | Heater needs 5V |
| GND | Power | GND | |
| **MQ7 CO Sensor** | | | |
| AOUT | Analog | GPIO 35 | ADC1_CH7 |
| VCC | Power | 5V | Heater needs 5V |
| GND | Power | GND | |
| **Solar Panel Monitor** | | | |
| + (via divider) | Analog | GPIO 32 | ADC1_CH4 |
| - | Power | GND | |
| **Battery Monitor** | | | |
| + (via divider) | Analog | GPIO 33 | ADC1_CH5 |
| - | Power | GND | |
| **PIR Motion Sensor** | | | |
| OUT | Digital | GPIO 13 | 0 or 1 |
| VCC | Power | 5V | |
| GND | Power | GND | |
| **Flame Sensor** | | | |
| DOUT | Digital | GPIO 12 | 0 = fire, 1 = safe |
| VCC | Power | 3.3V | or 5V |
| GND | Power | GND | |
| **Buzzer (Alert)** | | | 🔔 NEW! |
| + | Digital OUT | GPIO 15 | PWM capable |
| - | Power | GND | |
| **Status LED** | | | |
| Built-in | Digital OUT | GPIO 2 | Built-in ESP32 LED |

### Propulsion System (Optional)

| Component | Type | ESP32 Pin | Notes |
|-----------|------|-----------|-------|
| **HV Generator MOSFET** | | | |
| Gate | Digital OUT | GPIO 25 | 3.3V logic-level MOSFET |
| Drain | - | HV Circuit + | |
| Source | Power | GND | |
| **Thruster Left MOSFET** | | | |
| Gate | Digital OUT | GPIO 26 | |
| Drain | - | Motor + | |
| Source | Power | GND | |
| **Thruster Right MOSFET** | | | |
| Gate | Digital OUT | GPIO 27 | |
| Drain | - | Motor + | |
| Source | Power | GND | |
| **Servo Left (TVC)** | | | |
| Signal (Orange) | PWM | GPIO 25 | 50Hz PWM |
| VCC (Red) | Power | 5V External | NOT ESP32 5V! |
| GND (Brown) | Power | Common GND | |
| **Servo Right (TVC)** | | | |
| Signal (Orange) | PWM | GPIO 4 | 50Hz PWM |
| VCC (Red) | Power | 5V External | NOT ESP32 5V! |
| GND (Brown) | Power | Common GND | |

---

## 📡 GROUND STATION ESP32 - Complete Wiring

Much simpler - only LoRA module needed!

### Pin Assignment Table - Ground Station

| Component | Type | ESP32 Pin | Notes |
|-----------|------|-----------|-------|
| **LoRA SX1278** | | | Same as satellite |
| MOSI | SPI | GPIO 27 | |
| MISO | SPI | GPIO 19 | |
| SCK | SPI | GPIO 5 | |
| CS | SPI | GPIO 18 | |
| RST | Digital | GPIO 14 | |
| DIO0 (IRQ) | Digital | GPIO 26 | |
| VCC | Power | 3.3V | |
| GND | Power | GND | |
| **Status LED** | | | |
| Built-in | Digital OUT | GPIO 2 | |
| **RX LED (Optional)** | | | |
| + (via resistor) | Digital OUT | GPIO 4 | 220Ω resistor |
| - | Power | GND | |

---

## 🔌 Detailed Wiring Diagrams

### 1. Voltage Divider Circuit (Solar & Battery Monitoring)

ESP32 ADC pins can only handle **0-3.3V**. If your battery is 4.2V, you need a voltage divider!

```
Battery (+) ───┬─── 10kΩ ───┬─── GPIO 33 (ESP32)
               │            │
              BAT          10kΩ
              4.2V          │
               │           GND
               └─── GND

Voltage at GPIO 33 = 4.2V × (10k / (10k + 10k)) = 2.1V ✓ Safe!
```

**Component values:**
- R1 = 10kΩ (top resistor)
- R2 = 10kΩ (bottom resistor)
- Creates 2:1 voltage divider
- Max input: 6.6V → 3.3V at GPIO

**Same circuit for:**
- Solar panel voltage → GPIO 32
- Battery voltage → GPIO 33

### 2. I2C Sensor Bus

```
         ESP32
        ┌─────┐
   21 ──┤ SDA ├─── 4.7kΩ pull-up to 3.3V (optional, usually built-in)
        │     │
   22 ──┤ SCL ├─── 4.7kΩ pull-up to 3.3V (optional)
        └─────┘
           │ │
           │ └──────┬──────┬──────┬──────┐
           │        │      │      │      │
      ┌────┴───┐ ┌─┴──┐ ┌─┴──┐ ┌─┴──┐ ┌─┴──┐
      │ MPU    │ │BMP │ │TCS │ │BH  │ ...
      │ 6050   │ │280 │ │347 │ │1750│
      └────────┘ └────┘ └─25─┘ └────┘
      
All share SDA/SCL, different I2C addresses
```

**I2C Addresses:**
- MPU6050: `0x68` (or 0x69 with AD0 high)
- BMP280: `0x76` (or 0x77)
- TCS34725: `0x29`
- BH1750: `0x23` (or 0x5C with ADDR high)

**No conflicts! ✓**

### 3. LoRA Module Wiring

```
ESP32                    LoRA SX1278
                        ┌──────────┐
GPIO 27 (MOSI) ────────┤ MOSI     │
GPIO 19 (MISO) ────────┤ MISO     │
GPIO 5  (SCK)  ────────┤ SCK      │
GPIO 18 (CS)   ────────┤ NSS/CS   │
GPIO 14 (RST)  ────────┤ RESET    │
GPIO 26 (IRQ)  ────────┤ DIO0     │
3.3V ──────────────────┤ VCC      │
GND ───────────────────┤ GND      │
                       └──────────┘
                       Antenna ─┘
```

### 4. GPS Module Wiring

```
ESP32                    NEO-6M GPS
                        ┌──────────┐
GPIO 16 (RX2) ◄────────┤ TX       │
GPIO 17 (TX2) ─────────┤ RX       │
5V ────────────────────┤ VCC      │
GND ───────────────────┤ GND      │
                       └──────────┘
                       Antenna ─┘
```

**⚠️ GPS needs 5V!** Not 3.3V.

### 5. MOSFET Circuit (High Power Control)

```
                        +12V (Motor Power)
                          │
                          │
                     ┌────┴────┐
                     │  Motor  │
                     └────┬────┘
                          │
                       Drain
ESP32                  ┌──┴──┐
GPIO 25 ────10kΩ──────┤ Gate │ MOSFET (IRLZ44N)
          (optional)   └──┬──┘
                       Source
  GND ◄─────────────┬────┴────┬── Flyback Diode ──┐
                    │         │   (1N4007)        │
                    └─────────┴───────────────────┘
```

**Key points:**
- Use **logic-level MOSFETs** (Vgs < 3.3V)
- Recommended: IRLZ44N, IRL540N
- **Flyback diode** (1N4007) across motor (cathode to +)
- 10kΩ pull-down resistor on gate (keeps OFF by default)

### 6. Servo Connection

```
ESP32                 Servo Motor
                     ┌───────────┐
GPIO 32 (PWM) ───────┤ Signal    │ (Orange/Yellow)
                     │ (50Hz)    │
                     └───────────┘
                     
5V External ─────────┤ VCC       │ (Red)
Power Supply         │           │
(LM7805 or          └───────────┘
Buck Converter)      
                     
Common GND ──────────┤ GND       │ (Brown/Black)
                    └───────────┘
```

**⚠️ CRITICAL:** 
- **DO NOT** power servos from ESP32 5V pin!
- Use external 5V regulator (1-2A capable)
- Servos can draw 500mA+ each under load

---

## ⚡ Power Distribution

### Recommended Power Setup

```
Main Power Source (7-12V Battery or Power Supply)
        │
        ├─── 5V Regulator (LM7805 or Buck) ──┬─── ESP32 VIN
        │                                     ├─── GPS VCC
        │                                     ├─── Servos VCC
        │                                     ├─── MQ135/MQ7 VCC
        │                                     └─── PIR VCC
        │
        └─── 3.3V Regulator (from ESP32) ─────┬─── I2C Sensors
                                              ├─── LoRA VCC
                                              └─── Flame Sensor
                                              
Common GND ◄─────────────────────────────────────── ALL GROUNDS
```

**Current Requirements:**
- ESP32: ~200mA
- LoRA TX: ~120mA (peak)
- GPS: ~50mA
- I2C Sensors: ~5mA each (total ~20mA)
- MQ135/MQ7: ~150mA each (heater)
- Servos: ~500mA each (moving)
- **Total: ~1.5A minimum** (recommend 2A supply)

---

## 🔧 Assembly Tips

### 1. Build Order (Recommended)

1. **Test ESP32 alone** (blink LED)
2. **Add LoRA** (both transmitter & receiver)
3. **Add I2C sensors one at a time:**
   - MPU6050 first (test IMU)
   - BMP280 (test environmental)
   - TCS34725 (test color)
   - BH1750 (test light)
4. **Add GPS** (wait for satellite lock)
5. **Add analog sensors:**
   - Voltage dividers
   - MQ135, MQ7
6. **Add digital sensors:**
   - PIR, Flame sensor
7. **Add buzzer**
8. **Optional: Add servos/MOSFETs last**

### 2. Soldering Tips

- **Use breadboard first** for testing
- **Color-code wires:**
  - Red = Power (+)
  - Black = Ground (-)
  - Yellow/Green = Signals
  - Blue = I2C SDA
  - White = I2C SCL
- **Label everything!** (masking tape + marker)
- Keep wires as short as possible
- Use heat shrink tubing on exposed joints

### 3. Common Mistakes to Avoid

❌ **Wrong voltage levels:**
- GPS needs 5V, not 3.3V
- ADC pins only handle 0-3.3V (use voltage dividers!)
- I2C sensors need 3.3V

❌ **Shared ground forgotten:**
- All devices must share common ground
- Even if powered from different sources

❌ **I2C address conflicts:**
- Won't happen with our sensor selection
- But verify with I2C scanner if issues

❌ **Servo power from ESP32:**
- ESP32 can't supply servo current
- Always use external 5V regulator

❌ **No pull-down on MOSFETs:**
- Gate floats → random switching
- Always add 10kΩ to ground

---

## 🔍 Testing Checklist

**After wiring, test in this order:**

### Basic Tests
- [ ] Power LED on ESP32 lights up
- [ ] Serial monitor shows boot messages (115200 baud)
- [ ] I2C scanner finds all sensors (use I2C scanner sketch)
- [ ] GPS lock (can take 5 minutes outdoors)
- [ ] LoRA communication (both boards)

### Sensor Readings
- [ ] MPU6050: Accel shows ~9.8 m/s² on Z-axis
- [ ] BMP280: Temperature ~room temp, Pressure ~1013 hPa
- [ ] TCS34725: RGB values change with light
- [ ] BH1750: Lux changes from 0 (dark) to 10000+ (bright)
- [ ] GPS: Lat/Lon near your location
- [ ] Voltage dividers: Shows correct battery/solar voltage

### Output Tests
- [ ] Buzzer beeps on command
- [ ] Status LED blinks
- [ ] Servos move smoothly (if connected)
- [ ] MOSFETs switch on/off (if connected)

---

## 🛡️ Safety Precautions

### Electrical Safety
- ⚠️ **Check polarity** before powering on
- ⚠️ **Use fuses** on main power (1-2A)
- ⚠️ **Never exceed 3.3V** on ESP32 GPIO pins
- ⚠️ **Disconnect power** when wiring
- ⚠️ **Use appropriate wire gauge** (22-24 AWG for signals, 18-20 AWG for power)

### Component Protection
- Add **0.1µF capacitors** across each sensor's VCC-GND
- Add **flyback diodes** on all inductive loads (motors, relays)
- Use **current-limiting resistors** for LEDs (220Ω typically)
- **ESD protection:** Touch grounded metal before handling ESP32

### Fire Safety
- ✅ Test outdoors initially (MQ sensors heat up!)
- ✅ Have fire extinguisher nearby
- ✅ Monitor temperature of regulators
- ✅ Check for hot components after 5 minutes runtime

---

## 📸 Wiring Verification Photos (Recommended)

Before first power-on, take photos of:
1. Complete satellite wiring (overview)
2. I2C sensor cluster closeup
3. Power connections
4. LoRA module connections
5. GPS antenna placement

This helps with debugging later!

---

## 🔗 Quick Reference

**I2C Pins:** SDA=21, SCL=22  
**UART2 Pins:** RX=16, TX=17  
**Safe GPIO for analog:** 32, 33, 34, 35, 36, 39  
**PWM-capable:** Any GPIO  
**Power:** 5V=VIN, 3.3V=3V3, GND=GND  

**Need help?** Check `TROUBLESHOOTING.md` or serial monitor for error messages!

---

**Your complete CubeSat wiring is ready! 🛰️**

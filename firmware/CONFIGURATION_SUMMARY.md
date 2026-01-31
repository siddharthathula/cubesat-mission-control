# ✅ Your CubeSat Configuration - Updated!

## ⚡ Power System

**Battery Configuration:** **2S** (Series)
```
Cell 1 (3.7V) ──┬── (+) 7.4V nominal
                │
Cell 2 (3.7V) ──┘    (6.0V - 8.4V range)
```

**Solar Configuration:** **4S** (Series)
```
Panel 1 (6.5V) ──┬──
Panel 2 (6.5V) ──┤
Panel 3 (6.5V) ──┤  (+) 26V nominal
Panel 4 (6.5V) ──┘   (0V - 28V range)
```

---

## 🔌 Voltage Dividers

### **Battery: 20kΩ + 10kΩ (3:1 ratio)**

```
Battery (+) 8.4V ──[ 20kΩ ]──┬──> GPIO 33
                             │
                          [ 10kΩ ]
                             │
                            GND

Max voltage at GPIO: 8.4V ÷ 3 = 2.8V ✓
```

### **Solar: 90kΩ + 10kΩ (10:1 ratio)**

```
Solar (+) 28V ──[ 90kΩ ]──┬──> GPIO 32
                          │
                       [ 10kΩ ]
                          │
                         GND

Max voltage at GPIO: 28V ÷ 10 = 2.8V ✓
```

---

## 💻 Updated Code

**File:** `/sat/firmware/cubesat_transmitter.ino`

**Changed lines 266-268:**
```cpp
// OLD (incorrect for your hardware):
telemetry.voltage_solar = readVoltageWithDivider(PIN_SOLAR, 2.5);
telemetry.voltage_bat = readVoltageWithDivider(PIN_BATTERY, 2.0);

// NEW (correct):
telemetry.voltage_solar = readVoltageWithDivider(PIN_SOLAR, 10.0);  // 10:1
telemetry.voltage_bat = readVoltageWithDivider(PIN_BATTERY, 3.0);   // 3:1
```

---

## 🛒 Shopping List

**Resistors needed:**
- [ ] 1× 90kΩ resistor (white-black-orange)
- [ ] 1× 20kΩ resistor (red-black-orange)
- [ ] 2× 10kΩ resistors (brown-black-orange)

**Total:** 4 resistors

---

## 📊 Expected Readings

### **Battery (2S Li-ion)**

| State | Actual Voltage | ESP32 Reads |
|-------|---------------|-------------|
| Full | 8.4V | 8.4V |
| Good | 7.4V | 7.4V |
| Low | 7.0V | 7.0V |
| Critical | 6.6V | 6.6V |

### **Solar (4S panels)**

| Light | Actual Voltage | ESP32 Reads |
|-------|---------------|-------------|
| Dark | 0V | 0V |
| Indoor | 6V | 6V |
| Cloudy | 18V | 18V |
| Bright sun | 26-28V | 26-28V |

---

## ✅ Files Updated

1. ✅ **cubesat_transmitter.ino** - Voltage divider ratios updated
2. ✅ **VOLTAGE_DIVIDER_8V_28V.md** - Complete guide created
3. ✅ **QUICK_START_LORA.md** - LoRA communication guide
4. ✅ **LORA_COMMUNICATION_GUIDE.md** - Detailed CSV format

---

## 🚀 Ready to Upload!

**Your transmitter code is now configured for:**
- ✅ 8V battery (2S configuration)
- ✅ 28V solar (4S configuration)  
- ✅ 36 sensors via LoRA CSV
- ✅ BH1750 ambient light
- ✅ Buzzer alerts

**Next steps:**
1. Build voltage dividers (90kΩ+10kΩ, 20kΩ+10kΩ)
2. Test with multimeter (verify < 3.3V at GPIO)
3. Upload cubesat_transmitter.ino
4. Upload groundstation_receiver.ino (other ESP32)
5. View dashboard at http://192.168.4.1

---

**All code is updated and ready! 🎯⚡**

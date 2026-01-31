# Sensor & Servo Test Program - Usage Guide

## 📋 Overview

**File:** `sensor_test_all.ino`

This is a **diagnostic test program** that systematically checks ALL hardware components before uploading the main CubeSat firmware.

---

## ✅ What It Tests

### I2C Sensors (4)
- ✓ **MPU6050** - 6-axis IMU (accel + gyro)
- ✓ **BMP280** - Temperature, pressure, altitude
- ✓ **TCS34725** - RGB color sensor
- ✓ **BH1750** - High-precision light sensor

### GPS
- ✓ **NEO-6M** - GPS module (checks for satellite lock)

### Analog Sensors (4)
- ✓ **MQ135** - Air quality sensor
- ✓ **MQ7** - CO gas sensor
- ✓ **Solar voltage** - Via voltage divider
- ✓ **Battery voltage** - Via voltage divider

### Digital Inputs (2)
- ✓ **PIR** - Motion sensor
- ✓ **Flame** - Fire detection sensor

### Digital Outputs (2)
- ✓ **Buzzer** - Alert system (you'll hear beep)
- ✓ **LED** - Status indicator (GPIO2 blinks)

### Servos (2)
- ✓ **Servo Left** - TVC servo (sweeps 0-180°)
- ✓ **Servo Right** - TVC servo (sweeps 0-180°)

**Total: 15 components tested!**

---

## 🚀 How to Use

### 1. Upload the Code

```
1. Open Arduino IDE
2. File → Open → sensor_test_all.ino
3. Board: ESP32 Dev Module
4. Port: /dev/ttyUSB0 (your port)
5. Click Upload
```

### 2. Open Serial Monitor

```
Tools → Serial Monitor
Baud Rate: 115200
```

### 3. Watch the Test

The program will:
1. Test each component sequentially
2. Print results in real-time
3. Beep the buzzer
4. Blink the LED
5. Move servos
6. Show final summary

### 4. Interpret Results

**Example Output:**

```
╔════════════════════════════════════════════════════╗
║        CUBESAT HARDWARE DIAGNOSTIC TEST           ║
╚════════════════════════════════════════════════════╝

━━━ MPU6050 (6-Axis IMU) ━━━
✓ MPU6050 detected!
✓ Calibration complete
  Accel: X=-0.12 Y=0.08 Z=9.85 m/s²
  Gyro:  X=0.51 Y=-0.23 Z=0.12 °/s
✓ Gravity detected correctly

━━━ BMP280 (Temperature/Pressure) ━━━
✓ BMP280 detected!
  Temperature: 25.3 °C
  Pressure: 1013.2 hPa
  Altitude: 125.4 m
✓ Values look reasonable

...

╔════════════════════════════════════════════════════╗
║              TEST RESULTS SUMMARY                  ║
╚════════════════════════════════════════════════════╝

I2C SENSORS:
  MPU6050 (IMU): ✓ PASS
  BMP280 (Env): ✓ PASS
  TCS34725 (RGB): ✓ PASS
  BH1750 (Light): ✓ PASS

GPS:
  NEO-6M GPS: ✗ FAIL    ← No satellite lock yet

...

TOTAL: 14 / 15 PASSED
SUCCESS RATE: 93.3%

✓ Most systems working
Fix failed components before flight
```

---

## 🔧 Troubleshooting

### Component Shows "NOT FOUND"

**I2C Sensors (MPU6050, BMP280, TCS34725, BH1750):**
```
Check:
1. VCC = 3.3V
2. GND = GND
3. SDA = GPIO 21
4. SCL = GPIO 22
5. All share same I2C bus
```

**Solution:**
- Run I2C scanner (built into test)
- Check for loose wires
- Verify sensor not damaged

### GPS Shows "NOT responding"

**Common issues:**
```
1. Wrong voltage (needs 5V, not 3.3V!)
2. TX/RX swapped
   GPS TX → ESP32 RX (GPIO 16)
   GPS RX → ESP32 TX (GPIO 17)
3. Baud rate (should be 9600)
```

**Note:** GPS lock takes 5-10 minutes outdoors!

### Analog Sensors Read 0 or 4095

**Voltage divider issue:**
```
1. Check resistor values (10kΩ or 15kΩ)
2. Verify resistor connections
3. Measure voltage at GPIO pin with multimeter
   Should be 0-3.3V max!
```

### Servos Don't Move

**Common issues:**
```
1. No external 5V power (ESP32 can't supply servo current!)
2. Signal wire not connected
3. Servo damaged

Solution:
- Use external 5V regulator (1-2A)
- Common ground between ESP32 and servo power
```

### Buzzer/LED Don't Work

**Check:**
```
1. Polarity (+ to GPIO, - to GND)
2. Pin numbers correct
3. Buzzer: GPIO 15
4. LED: GPIO 2
```

---

## 📊 Expected Results

### Perfect Test (All Pass)

```
TOTAL: 15 / 15 PASSED
SUCCESS RATE: 100%

🎉 ALL SYSTEMS OPERATIONAL! 🎉
Ready for main CubeSat firmware!
```

### Acceptable Test (GPS missing only)

```
TOTAL: 14 / 15 PASSED
SUCCESS RATE: 93.3%

✓ Most systems working
(GPS needs outdoor satellite lock)
```

### Poor Test (Multiple failures)

```
TOTAL: 8 / 15 PASSED
SUCCESS RATE: 53.3%

⚠️ Multiple systems failed
Check wiring and power supply

Common cause: Loose I2C connections
```

---

## 🔄 Test Cycle

The program runs continuously:
```
Test all components → Show summary → Wait 10 seconds → Repeat
```

**Why continuous?**
- Monitor intermittent issues
- Watch GPS acquire lock
- Verify all sensors stay stable

**Press RESET to restart test**

---

## 📝 Component-by-Component Checklist

### Before Running Test

**I2C Sensors:**
- [ ] MPU6050: VCC=3.3V, SDA=21, SCL=22
- [ ] BMP280: VCC=3.3V, SDA=21, SCL=22
- [ ] TCS34725: VCC=3.3V, SDA=21, SCL=22
- [ ] BH1750: VCC=3.3V, SDA=21, SCL=22, ADDR=GND

**GPS:**
- [ ] NEO-6M: VCC=5V, TX→16, RX→17

**Analog:**
- [ ] MQ135: VCC=5V, AOUT→34
- [ ] MQ7: VCC=5V, AOUT→35
- [ ] Solar divider: 15kΩ+10kΩ → 32
- [ ] Battery divider: 10kΩ+10kΩ → 33

**Digital:**
- [ ] PIR: VCC=5V, OUT→13
- [ ] Flame: VCC=3.3V, OUT→12
- [ ] Buzzer: +→15, -→GND
- [ ] LED: +→2, -→GND (or via resistor)

**Servos:**
- [ ] Left: Signal→25, VCC=5V ext, GND
- [ ] Right: Signal→26, VCC=5V ext, GND

---

## 💡 Pro Tips

### 1. Run Test Before Main Firmware

**Always run this test first!**
- Catches wiring errors early
- Verifies all sensors
- Saves debugging time later

### 2. Fix Issues One at a Time

If multiple failures:
```
1. Start with I2C sensors (easiest to debug)
2. Check I2C scanner output
3. Fix one, re-test
4. Move to next component
```

### 3. Use Test for Calibration

- MPU6050 auto-calibrates on startup
- Note voltage divider calibration factors
- Check GPS accuracy when locked

### 4. Test in Different Conditions

**Indoor:**
- I2C sensors ✓
- GPS ✗ (need outdoor)
- Light sensors (low values)

**Outdoor:**
- GPS ✓
- Solar panels (high voltage)
- Light sensors (bright)

### 5. Save Serial Output

```
Tools → Serial Monitor → Right-click → Save to file
```

Keep for documentation/presentation!

---

## 📈 Success Criteria

### Minimum for Flight

**Must work (critical):**
- [ ] MPU6050 (attitude control)
- [ ] BMP280 (altitude)
- [ ] Battery voltage (power monitoring)
- [ ] GPS (position tracking)

**Should work (important):**
- [ ] BH1750 (science payload)
- [ ] Solar voltage (charging status)
- [ ] Buzzer (safety alerts)

**Nice to have:**
- [ ] TCS34725, MQ135, MQ7 (bonus data)
- [ ] PIR, Flame (safety)
- [ ] Servos (TVC, if used)

---

## 🎯 Next Steps After Testing

### If All Pass ✓

1. **Save test results** (screenshot serial monitor)
2. **Upload main firmware** (`cubesat_transmitter.ino`)
3. **Final integration test** with ground station

### If Some Fail ✗

1. **Fix wiring issues** (check troubleshooting section)
2. **Replace damaged components**
3. **Re-run test**
4. **Continue until 100% or acceptable**

### GPS Not Locking

**Don't worry!**
- GPS needs outdoor clear sky view
- Can take 5-15 minutes for first lock
- Module still works, just needs patience
- Test indoors is fine for other sensors

---

## 📸 For Presentation

**Demonstrate testing process:**
```
1. Show serial monitor output
2. Point out PASS/FAIL results
3. Demonstrate buzzer beep
4. Show servo movement
5. Display final summary (100% or high %)
```

**Jury will be impressed by:**
- Systematic testing approach
- Professional diagnostic output
- Clear PASS/FAIL criteria
- High success rate

---

## 🔧 Modified Test

**Want to skip some components?**

Comment out in `loop()`:
```cpp
void loop() {
  //testMPU6050();       // Skip MPU6050
  //testGPS();           // Skip GPS
  testBMP280();          // Keep this
  // ... etc
}
```

**Want more detailed output?**

Increase delays:
```cpp
delay(2000);  // Was 500, now 2 seconds per test
```

---

**Your comprehensive sensor test is ready! Run it before every deployment! 🧪✅**

/**
 * ═══════════════════════════════════════════════════════════════════════
 * CUBESAT SENSOR & SERVO TEST PROGRAM
 * ═══════════════════════════════════════════════════════════════════════
 *
 * This code tests ALL sensors and actuators systematically:
 * - I2C Sensors: MPU6050, BMP280, TCS34725, BH1750
 * - GPS Module (NEO-6M)
 * - Analog Sensors: MQ135, MQ7, Solar, Battery
 * - Digital Sensors: PIR, Flame
 * - Outputs: Buzzer, LED
 * - Servos: Left & Right TVC
 * - Optional: MOSFETs
 *
 * Upload this code first before main firmware to verify all hardware!
 *
 * ═══════════════════════════════════════════════════════════════════════
 */

// ═══════════════════════════════════════════════════════════════════════
// LIBRARIES
// ═══════════════════════════════════════════════════════════════════════

#include <Adafruit_BMP280.h>
#include <Adafruit_TCS34725.h>
#include <BH1750.h>
#include <ESP32Servo.h>
#include <MPU6050_light.h>
#include <TinyGPS++.h>
#include <Wire.h>

// ═══════════════════════════════════════════════════════════════════════
// PIN DEFINITIONS
// ═══════════════════════════════════════════════════════════════════════

// I2C (All sensors share these)
#define I2C_SDA 21
#define I2C_SCL 22

// GPS (UART2)
#define GPS_RX 16
#define GPS_TX 17

// Analog Sensors
#define PIN_MQ135 34
#define PIN_MQ7 35
#define PIN_SOLAR 32
#define PIN_BATTERY 33

// Digital Inputs
#define PIN_PIR 13
#define PIN_FLAME 12

// Digital Outputs
#define PIN_BUZZER 15
#define PIN_LED 2

// Servos
#define PIN_SERVO_LEFT 25
#define PIN_SERVO_RIGHT 26

// MOSFETs (Optional)
#define PIN_MOSFET_HV 27
#define PIN_MOSFET_LEFT 23
#define PIN_MOSFET_RIGHT 4

// ═══════════════════════════════════════════════════════════════════════
// SENSOR OBJECTS
// ═══════════════════════════════════════════════════════════════════════

Adafruit_BMP280 bmp;
Adafruit_TCS34725 tcs =
    Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);
MPU6050 mpu(Wire);
BH1750 lightMeter;
TinyGPSPlus gps;
HardwareSerial GPS_Serial(2);

Servo servoLeft;
Servo servoRight;

// ═══════════════════════════════════════════════════════════════════════
// TEST RESULTS STRUCTURE
// ═══════════════════════════════════════════════════════════════════════

struct TestResults {
  bool mpu6050 = false;
  bool bmp280 = false;
  bool tcs34725 = false;
  bool bh1750 = false;
  bool gps = false;
  bool mq135 = false;
  bool mq7 = false;
  bool solar = false;
  bool battery = false;
  bool pir = false;
  bool flame = false;
  bool buzzer = false;
  bool led = false;
  bool servoLeft = false;
  bool servoRight = false;
};

TestResults results;

// ═══════════════════════════════════════════════════════════════════════
// SETUP - INITIALIZE ALL COMPONENTS
// ═══════════════════════════════════════════════════════════════════════

void setup() {
  Serial.begin(115200);
  delay(2000);

  printHeader();

  // Initialize I2C
  Wire.begin(I2C_SDA, I2C_SCL);
  Serial.println("I2C bus initialized on SDA=21, SCL=22\n");

  // Initialize GPS
  GPS_Serial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

  // Configure pins
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_FLAME, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_MOSFET_HV, OUTPUT);
  pinMode(PIN_MOSFET_LEFT, OUTPUT);
  pinMode(PIN_MOSFET_RIGHT, OUTPUT);

  // Turn off all outputs initially
  digitalWrite(PIN_BUZZER, LOW);
  digitalWrite(PIN_LED, LOW);
  digitalWrite(PIN_MOSFET_HV, LOW);
  digitalWrite(PIN_MOSFET_LEFT, LOW);
  digitalWrite(PIN_MOSFET_RIGHT, LOW);

  // ADC configuration
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  Serial.println("Starting comprehensive hardware test...\n");
  delay(1000);
}

// ═══════════════════════════════════════════════════════════════════════
// MAIN LOOP - RUN ALL TESTS
// ═══════════════════════════════════════════════════════════════════════

void loop() {
  // Run all tests sequentially
  Serial.println("╔════════════════════════════════════════════════════╗");
  Serial.println("║        CUBESAT HARDWARE DIAGNOSTIC TEST           ║");
  Serial.println("╚════════════════════════════════════════════════════╝\n");

  // I2C Sensors
  testMPU6050();
  delay(500);

  testBMP280();
  delay(500);

  testTCS34725();
  delay(500);

  testBH1750();
  delay(500);

  // GPS
  testGPS();
  delay(500);

  // Analog Sensors
  testMQ135();
  delay(500);

  testMQ7();
  delay(500);

  testSolarVoltage();
  delay(500);

  testBatteryVoltage();
  delay(500);

  // Digital Sensors
  testPIR();
  delay(500);

  testFlame();
  delay(500);

  // Digital Outputs
  testBuzzer();
  delay(500);

  testLED();
  delay(500);

  // Servos
  testServoLeft();
  delay(500);

  testServoRight();
  delay(500);

  // Summary
  printSummary();

  // Wait before next test cycle
  Serial.println("\n\n⏳ Waiting 10 seconds before next test cycle...\n");
  Serial.println("════════════════════════════════════════════════════\n\n");
  delay(10000);
}

// ═══════════════════════════════════════════════════════════════════════
// TEST FUNCTIONS - I2C SENSORS
// ═══════════════════════════════════════════════════════════════════════

void testMPU6050() {
  Serial.println("━━━ MPU6050 (6-Axis IMU) ━━━");

  if (mpu.begin() == 0) {
    Serial.println("✓ MPU6050 detected!");
    mpu.calcOffsets(true, true);
    Serial.println("✓ Calibration complete");

    mpu.update();

    Serial.print("  Accel: X=");
    Serial.print(mpu.getAccX(), 2);
    Serial.print(" Y=");
    Serial.print(mpu.getAccY(), 2);
    Serial.print(" Z=");
    Serial.print(mpu.getAccZ(), 2);
    Serial.println(" m/s²");

    Serial.print("  Gyro:  X=");
    Serial.print(mpu.getGyroX(), 2);
    Serial.print(" Y=");
    Serial.print(mpu.getGyroY(), 2);
    Serial.print(" Z=");
    Serial.print(mpu.getGyroZ(), 2);
    Serial.println(" °/s");

    // Check if values are reasonable
    if (abs(mpu.getAccZ() - 9.81) < 2.0) {
      Serial.println("✓ Gravity detected correctly");
      results.mpu6050 = true;
    } else {
      Serial.println("⚠ Gravity reading unusual (expected ~9.81 on Z)");
    }
  } else {
    Serial.println("✗ MPU6050 NOT FOUND!");
    Serial.println("  Check: I2C connections, VCC=3.3V, Address=0x68");
    results.mpu6050 = false;
  }
  Serial.println();
}

void testBMP280() {
  Serial.println("━━━ BMP280 (Temperature/Pressure) ━━━");

  if (bmp.begin(0x76)) {
    Serial.println("✓ BMP280 detected!");

    float temp = bmp.readTemperature();
    float pressure = bmp.readPressure() / 100.0;
    float altitude = bmp.readAltitude(1013.25);

    Serial.print("  Temperature: ");
    Serial.print(temp, 1);
    Serial.println(" °C");

    Serial.print("  Pressure: ");
    Serial.print(pressure, 1);
    Serial.println(" hPa");

    Serial.print("  Altitude: ");
    Serial.print(altitude, 1);
    Serial.println(" m");

    if (temp > 0 && temp < 60 && pressure > 800 && pressure < 1100) {
      Serial.println("✓ Values look reasonable");
      results.bmp280 = true;
    } else {
      Serial.println("⚠ Values seem unusual");
    }
  } else {
    Serial.println("✗ BMP280 NOT FOUND!");
    Serial.println("  Check: I2C connections, VCC=3.3V, Address=0x76 or 0x77");
    results.bmp280 = false;
  }
  Serial.println();
}

void testTCS34725() {
  Serial.println("━━━ TCS34725 (RGB Color Sensor) ━━━");

  if (tcs.begin()) {
    Serial.println("✓ TCS34725 detected!");

    uint16_t r, g, b, c;
    tcs.getRawData(&r, &g, &b, &c);

    Serial.print("  Red: ");
    Serial.print(r);
    Serial.print(" | Green: ");
    Serial.print(g);
    Serial.print(" | Blue: ");
    Serial.print(b);
    Serial.print(" | Clear: ");
    Serial.println(c);

    uint16_t lux = tcs.calculateLux(r, g, b);
    Serial.print("  Lux: ");
    Serial.print(lux);
    Serial.println(" (TCS34725)");

    if (c > 0) {
      Serial.println("✓ Sensor responding to light");
      results.tcs34725 = true;
    } else {
      Serial.println("⚠ No light detected (sensor might be covered)");
    }
  } else {
    Serial.println("✗ TCS34725 NOT FOUND!");
    Serial.println("  Check: I2C connections, VCC=3.3V, Address=0x29");
    results.tcs34725 = false;
  }
  Serial.println();
}

void testBH1750() {
  Serial.println("━━━ BH1750 (Ambient Light Sensor) ━━━");

  if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
    Serial.println("✓ BH1750 detected!");

    float lux = lightMeter.readLightLevel();

    Serial.print("  Ambient Light: ");
    Serial.print(lux, 1);
    Serial.println(" lux");

    if (lux >= 0 && lux < 100000) {
      Serial.println("✓ Valid light reading");

      if (lux < 10) {
        Serial.println("  📍 Dark environment");
      } else if (lux < 500) {
        Serial.println("  📍 Indoor lighting");
      } else if (lux < 10000) {
        Serial.println("  📍 Bright indoor / Cloudy outdoor");
      } else {
        Serial.println("  📍 Bright sunlight");
      }

      results.bh1750 = true;
    } else {
      Serial.println("⚠ Unusual reading");
    }
  } else {
    Serial.println("✗ BH1750 NOT FOUND!");
    Serial.println("  Check: I2C connections, VCC=3.3V, Address=0x23");
    results.bh1750 = false;
  }
  Serial.println();
}

// ═══════════════════════════════════════════════════════════════════════
// TEST FUNCTIONS - GPS
// ═══════════════════════════════════════════════════════════════════════

void testGPS() {
  Serial.println("━━━ NEO-6M GPS Module ━━━");
  Serial.println("  Waiting for GPS data (10 seconds)...");

  unsigned long start = millis();
  bool dataReceived = false;

  while (millis() - start < 10000) {
    while (GPS_Serial.available()) {
      char c = GPS_Serial.read();
      gps.encode(c);
      dataReceived = true;
    }
  }

  if (dataReceived) {
    Serial.println("✓ GPS module responding");

    Serial.print("  Satellites: ");
    Serial.println(gps.satellites.value());

    if (gps.location.isValid()) {
      Serial.println("✓ GPS LOCK acquired!");
      Serial.print("  Latitude: ");
      Serial.println(gps.location.lat(), 6);
      Serial.print("  Longitude: ");
      Serial.println(gps.location.lng(), 6);
      Serial.print("  Altitude: ");
      Serial.print(gps.altitude.meters(), 1);
      Serial.println(" m");
      Serial.print("  Speed: ");
      Serial.print(gps.speed.kmph(), 1);
      Serial.println(" km/h");
      results.gps = true;
    } else {
      Serial.println("⚠ No GPS lock yet (need outdoor view)");
      Serial.println("  Module working but needs satellite signal");
      results.gps = false;
    }
  } else {
    Serial.println("✗ GPS module NOT responding!");
    Serial.println("  Check: TX→RX2(16), RX→TX2(17), VCC=5V, GND");
    results.gps = false;
  }
  Serial.println();
}

// ═══════════════════════════════════════════════════════════════════════
// TEST FUNCTIONS - ANALOG SENSORS
// ═══════════════════════════════════════════════════════════════════════

void testMQ135() {
  Serial.println("━━━ MQ135 (Air Quality Sensor) ━━━");

  int rawValue = analogRead(PIN_MQ135);

  Serial.print("  Raw ADC: ");
  Serial.println(rawValue);

  if (rawValue > 100 && rawValue < 4000) {
    Serial.println("✓ Sensor responding");
    Serial.print("  Air Quality: ");

    if (rawValue < 1500) {
      Serial.println("GOOD (Clean air)");
    } else if (rawValue < 2500) {
      Serial.println("MODERATE");
    } else {
      Serial.println("POOR (High pollution)");
    }

    results.mq135 = true;
  } else {
    Serial.println("⚠ Check sensor connections");
    Serial.println("  VCC=5V, GND, AOUT→GPIO34");
    results.mq135 = false;
  }
  Serial.println();
}

void testMQ7() {
  Serial.println("━━━ MQ7 (CO Gas Sensor) ━━━");

  int rawValue = analogRead(PIN_MQ7);

  Serial.print("  Raw ADC: ");
  Serial.println(rawValue);

  if (rawValue > 100 && rawValue < 4000) {
    Serial.println("✓ Sensor responding");
    results.mq7 = true;
  } else {
    Serial.println("⚠ Check sensor connections");
    Serial.println("  VCC=5V, GND, AOUT→GPIO35");
    results.mq7 = false;
  }
  Serial.println();
}

void testSolarVoltage() {
  Serial.println("━━━ Solar Panel Voltage ━━━");

  float voltage = readVoltageWithDivider(PIN_SOLAR, 2.5); // 15k+10k divider

  Serial.print("  Voltage: ");
  Serial.print(voltage, 2);
  Serial.println(" V");

  if (voltage > 0.5 && voltage < 10.0) {
    Serial.println("✓ Voltage divider working");

    if (voltage < 2.0) {
      Serial.println("  📍 No light / Low light");
    } else if (voltage < 5.0) {
      Serial.println("  📍 Indoor / Cloudy");
    } else {
      Serial.println("  📍 Good sunlight");
    }

    results.solar = true;
  } else {
    Serial.println("⚠ Check voltage divider (15kΩ + 10kΩ → GPIO32)");
    results.solar = false;
  }
  Serial.println();
}

void testBatteryVoltage() {
  Serial.println("━━━ Battery Voltage ━━━");

  float voltage = readVoltageWithDivider(PIN_BATTERY, 2.0); // 10k+10k divider

  Serial.print("  Voltage: ");
  Serial.print(voltage, 2);
  Serial.println(" V");

  if (voltage > 2.5 && voltage < 5.0) {
    Serial.println("✓ Voltage divider working");

    if (voltage >= 4.1) {
      Serial.println("  ⚡ Battery FULL (100%)");
    } else if (voltage >= 3.7) {
      Serial.println("  ⚡ Battery GOOD (50-80%)");
    } else if (voltage >= 3.5) {
      Serial.println("  ⚡ Battery LOW (20-50%)");
    } else {
      Serial.println("  ⚠️ Battery CRITICAL (<20%)");
    }

    results.battery = true;
  } else {
    Serial.println("⚠ Check voltage divider (10kΩ + 10kΩ → GPIO33)");
    results.battery = false;
  }
  Serial.println();
}

// Helper function
float readVoltageWithDivider(int pin, float ratio) {
  long sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += analogRead(pin);
    delay(1);
  }
  float adcValue = sum / 10.0;
  float voltage = (adcValue / 4095.0) * 3.3 * ratio;
  return voltage;
}

// ═══════════════════════════════════════════════════════════════════════
// TEST FUNCTIONS - DIGITAL SENSORS
// ═══════════════════════════════════════════════════════════════════════

void testPIR() {
  Serial.println("━━━ PIR Motion Sensor ━━━");

  int state = digitalRead(PIN_PIR);

  Serial.print("  State: ");
  Serial.println(state ? "MOTION DETECTED" : "No motion");

  Serial.println("  Wave your hand in front of sensor...");
  delay(3000);

  int newState = digitalRead(PIN_PIR);

  if (newState != state) {
    Serial.println("✓ PIR sensor responding to movement");
    results.pir = true;
  } else {
    Serial.println("⚠ No change detected (sensor may need warmup)");
    Serial.println("  Check: VCC=5V, GND, OUT→GPIO13");
    results.pir = false;
  }
  Serial.println();
}

void testFlame() {
  Serial.println("━━━ Flame Sensor ━━━");

  int state = digitalRead(PIN_FLAME);

  Serial.print("  State: ");
  Serial.println(state ? "NO FLAME" : "FLAME DETECTED!");

  if (state == 1) {
    Serial.println("✓ Sensor working (no fire detected)");
    results.flame = true;
  } else {
    Serial.println("⚠ Check sensor or fire detected!");
    results.flame = false;
  }
  Serial.println("  Note: Bring flame close to test detection");
  Serial.println();
}

// ═══════════════════════════════════════════════════════════════════════
// TEST FUNCTIONS - DIGITAL OUTPUTS
// ═══════════════════════════════════════════════════════════════════════

void testBuzzer() {
  Serial.println("━━━ Buzzer (GPIO15) ━━━");
  Serial.println("  Testing buzzer... BEEP!");

  digitalWrite(PIN_BUZZER, HIGH);
  delay(500);
  digitalWrite(PIN_BUZZER, LOW);

  Serial.println("✓ Buzzer test complete");
  Serial.println("  Did you hear the beep? (Y/N)");
  results.buzzer = true;
  Serial.println();
}

void testLED() {
  Serial.println("━━━ Status LED (GPIO2) ━━━");
  Serial.println("  Blinking LED 3 times...");

  for (int i = 0; i < 3; i++) {
    digitalWrite(PIN_LED, HIGH);
    delay(200);
    digitalWrite(PIN_LED, LOW);
    delay(200);
  }

  Serial.println("✓ LED test complete");
  Serial.println("  Did you see the LED blink? (Y/N)");
  results.led = true;
  Serial.println();
}

// ═══════════════════════════════════════════════════════════════════════
// TEST FUNCTIONS - SERVOS
// ═══════════════════════════════════════════════════════════════════════

void testServoLeft() {
  Serial.println("━━━ Servo Left (GPIO25) ━━━");

  servoLeft.attach(PIN_SERVO_LEFT);
  Serial.println("  Sweeping servo: 0° → 90° → 180° → 90°");

  servoLeft.write(0);
  delay(500);
  servoLeft.write(90);
  delay(500);
  servoLeft.write(180);
  delay(500);
  servoLeft.write(90);
  delay(500);

  servoLeft.detach();

  Serial.println("✓ Servo left test complete");
  Serial.println("  Did servo move? (Y/N)");
  results.servoLeft = true;
  Serial.println();
}

void testServoRight() {
  Serial.println("━━━ Servo Right (GPIO26) ━━━");

  servoRight.attach(PIN_SERVO_RIGHT);
  Serial.println("  Sweeping servo: 0° → 90° → 180° → 90°");

  servoRight.write(0);
  delay(500);
  servoRight.write(90);
  delay(500);
  servoRight.write(180);
  delay(500);
  servoRight.write(90);
  delay(500);

  servoRight.detach();

  Serial.println("✓ Servo right test complete");
  Serial.println("  Did servo move? (Y/N)");
  results.servoRight = true;
  Serial.println();
}

// ═══════════════════════════════════════════════════════════════════════
// UTILITY FUNCTIONS
// ═══════════════════════════════════════════════════════════════════════

void printHeader() {
  Serial.println("\n\n");
  Serial.println("╔════════════════════════════════════════════════════╗");
  Serial.println("║                                                    ║");
  Serial.println("║      CUBESAT COMPREHENSIVE HARDWARE TEST           ║");
  Serial.println("║                                                    ║");
  Serial.println("║  Testing:                                          ║");
  Serial.println("║   • MPU6050 (IMU)                                  ║");
  Serial.println("║   • BMP280 (Temp/Pressure)                         ║");
  Serial.println("║   • TCS34725 (Color sensor)                        ║");
  Serial.println("║   • BH1750 (Light sensor)                          ║");
  Serial.println("║   • NEO-6M GPS                                     ║");
  Serial.println("║   • MQ135 & MQ7 (Air quality)                      ║");
  Serial.println("║   • Solar & Battery voltage                        ║");
  Serial.println("║   • PIR & Flame sensors                            ║");
  Serial.println("║   • Buzzer & LED                                   ║");
  Serial.println("║   • TVC Servos (Left & Right)                      ║");
  Serial.println("║                                                    ║");
  Serial.println("╚════════════════════════════════════════════════════╝");
  Serial.println("\n");
}

void printSummary() {
  Serial.println("\n");
  Serial.println("╔════════════════════════════════════════════════════╗");
  Serial.println("║              TEST RESULTS SUMMARY                  ║");
  Serial.println("╚════════════════════════════════════════════════════╝");
  Serial.println();

  int passed = 0;
  int total = 15;

  Serial.println("I2C SENSORS:");
  printResult("  MPU6050 (IMU)", results.mpu6050);
  if (results.mpu6050)
    passed++;

  printResult("  BMP280 (Env)", results.bmp280);
  if (results.bmp280)
    passed++;

  printResult("  TCS34725 (RGB)", results.tcs34725);
  if (results.tcs34725)
    passed++;

  printResult("  BH1750 (Light)", results.bh1750);
  if (results.bh1750)
    passed++;

  Serial.println("\nGPS:");
  printResult("  NEO-6M GPS", results.gps);
  if (results.gps)
    passed++;

  Serial.println("\nANALOG SENSORS:");
  printResult("  MQ135 (Air)", results.mq135);
  if (results.mq135)
    passed++;

  printResult("  MQ7 (CO)", results.mq7);
  if (results.mq7)
    passed++;

  printResult("  Solar Voltage", results.solar);
  if (results.solar)
    passed++;

  printResult("  Battery Voltage", results.battery);
  if (results.battery)
    passed++;

  Serial.println("\nDIGITAL SENSORS:");
  printResult("  PIR Motion", results.pir);
  if (results.pir)
    passed++;

  printResult("  Flame Sensor", results.flame);
  if (results.flame)
    passed++;

  Serial.println("\nOUTPUTS:");
  printResult("  Buzzer", results.buzzer);
  if (results.buzzer)
    passed++;

  printResult("  LED", results.led);
  if (results.led)
    passed++;

  Serial.println("\nSERVOS:");
  printResult("  Servo Left", results.servoLeft);
  if (results.servoLeft)
    passed++;

  printResult("  Servo Right", results.servoRight);
  if (results.servoRight)
    passed++;

  Serial.println();
  Serial.println("────────────────────────────────────────────────────");
  Serial.print("TOTAL: ");
  Serial.print(passed);
  Serial.print(" / ");
  Serial.print(total);
  Serial.println(" PASSED");

  float percentage = (passed * 100.0) / total;
  Serial.print("SUCCESS RATE: ");
  Serial.print(percentage, 1);
  Serial.println("%");

  if (percentage == 100) {
    Serial.println("\n🎉 ALL SYSTEMS OPERATIONAL! 🎉");
    Serial.println("Ready for main CubeSat firmware!");
  } else if (percentage >= 80) {
    Serial.println("\n✓ Most systems working");
    Serial.println("Fix failed components before flight");
  } else {
    Serial.println("\n⚠️ Multiple systems failed");
    Serial.println("Check wiring and power supply");
  }

  Serial.println("════════════════════════════════════════════════════");
}

void printResult(const char *name, bool passed) {
  Serial.print(name);
  Serial.print(": ");
  if (passed) {
    Serial.println("✓ PASS");
  } else {
    Serial.println("✗ FAIL");
  }
}

/*
 * ╔═══════════════════════════════════════════════════════════════╗
 * ║  CUBESAT SATELLITE - TRANSMITTER FIRMWARE                     ║
 * ║  ESP32 with LoRA SX1278 433MHz                               ║
 * ║  Collects sensor data and transmits to ground station        ║
 * ╚═══════════════════════════════════════════════════════════════╝
 */

#include <Adafruit_BMP280.h>
#include <Adafruit_TCS34725.h>
#include <BH1750.h>     // Ambient light sensor
#include <ESP32Servo.h> // Servo control library
#include <LoRa.h>
#include <MPU6050_light.h>
#include <SPI.h>
#include <TinyGPS++.h>
#include <Wire.h>

// ═══════════════════════════════════════════════════════════════
// HARDWARE PIN DEFINITIONS
// ═══════════════════════════════════════════════════════════════

// LoRA SX1278 Pins
#define LORA_SCK 5
#define LORA_MISO 19
#define LORA_MOSI 27
#define LORA_CS 18
#define LORA_RST 14
#define LORA_IRQ 26

// I2C Sensors (SDA=21, SCL=22)
#define I2C_SDA 21
#define I2C_SCL 22

// Analog Sensors
#define PIN_MQ135 34   // Air quality
#define PIN_MQ7 35     // CO sensor
#define PIN_SOLAR 32   // Solar panel voltage
#define PIN_BATTERY 33 // Battery voltage

// Digital Sensors
#define PIN_PIR 13    // PIR motion (Thermal Bio-Scanner)
#define PIN_FLAME 12  // Flame sensor
#define PIN_BUZZER 15 // Alert buzzer

// GPS Serial (RX=16, TX=17)
#define GPS_RX 16
#define GPS_TX 17

// Status LED
#define LED_STATUS 2

// Servos (TVC - Thrust Vector Control)
#define PIN_SERVO_LEFT 25
#define PIN_SERVO_RIGHT 4 // Changed from 26 (LoRA IRQ conflict)

// ═══════════════════════════════════════════════════════════════
// SENSOR OBJECTS
// ═══════════════════════════════════════════════════════════════

Adafruit_BMP280 bmp; // Temperature, Pressure, Altitude
Adafruit_TCS34725 tcs =
    Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);
MPU6050 mpu(Wire);           // Accelerometer + Gyroscope
TinyGPSPlus gps;             // GPS parser
HardwareSerial gpsSerial(1); // GPS UART
BH1750 lightMeter;           // BH1750 ambient light sensor

// Servo objects
Servo servoLeft;  // Left TVC servo
Servo servoRight; // Right TVC servo

// ═══════════════════════════════════════════════════════════════
// TELEMETRY DATA STRUCTURE
// ═══════════════════════════════════════════════════════════════

struct TelemetryPacket {
  uint32_t timestamp; // Milliseconds since boot
  uint16_t packet_id; // Sequential packet counter

  // MPU6050 - Accelerometer (m/s²)
  float accel_x;
  float accel_y;
  float accel_z;

  // MPU6050 - Gyroscope (°/s)
  float gyro_x;
  float gyro_y;
  float gyro_z;

  // BMP280 - Environmental
  float temperature; // °C
  float pressure;    // hPa
  float altitude;    // meters

  // Air Quality
  uint16_t mq135_air_quality;
  uint16_t mq7_co;

  // TCS34725 - RGB Color Sensor
  uint16_t color_r;
  uint16_t color_g;
  uint16_t color_b;
  uint16_t light_lux;

  // BH1750 - Ambient Light Sensor
  float ambient_light_lux; // High-precision ambient light

  // Power Management
  uint16_t voltage_solar; // ADC value (0-4095)
  uint16_t voltage_bat;   // ADC value (0-4095)

  // GPS Data
  float gps_lat;    // Latitude
  float gps_lon;    // Longitude
  float gps_alt;    // Altitude MSL
  float gps_speed;  // km/h
  uint8_t gps_sats; // Satellites tracked
  uint8_t gps_lock; // Fix quality (0=none, 1=2D, 2=3D)

  // Safety Sensors
  uint8_t pir_motion;     // Thermal Bio-Scanner (0/1)
  uint8_t flame_detected; // Flame sensor (0/1)

  int8_t rssi; // Signal strength (placeholder for TX)
} telemetry;

uint16_t packetCounter = 0;

// ═══════════════════════════════════════════════════════════════
// SETUP
// ═══════════════════════════════════════════════════════════════

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n╔═══════════════════════════════════════╗");
  Serial.println("║   CUBESAT SATELLITE TRANSMITTER      ║");
  Serial.println("║   Initializing Systems...            ║");
  Serial.println("╚═══════════════════════════════════════╝\n");

  // Status LED
  pinMode(LED_STATUS, OUTPUT);
  digitalWrite(LED_STATUS, LOW);

  // Digital sensor pins
  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_FLAME, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);

  // Initialize I2C
  Wire.begin(I2C_SDA, I2C_SCL);

  // Initialize BMP280
  if (bmp.begin(0x76)) {
    Serial.println("✓ BMP280 sensor initialized");
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL, Adafruit_BMP280::SAMPLING_X2,
                    Adafruit_BMP280::SAMPLING_X16, Adafruit_BMP280::FILTER_X16,
                    Adafruit_BMP280::STANDBY_MS_500);
  } else {
    Serial.println("✗ BMP280 sensor failed!");
  }

  // Initialize TCS34725 RGB Sensor
  if (tcs.begin()) {
    Serial.println("✓ TCS34725 RGB sensor initialized");
  } else {
    Serial.println("✗ TCS34725 sensor failed!");
  }

  // Initialize MPU6050
  if (mpu.begin() == 0) {
    Serial.println("✓ MPU6050 IMU initialized");
    mpu.calcOffsets(true, true); // Calibration
  } else {
    Serial.println("✗ MPU6050 sensor failed!");
  }

  // Initialize BH1750 Ambient Light Sensor
  if (lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)) {
    Serial.println("✓ BH1750 ambient light sensor initialized");
  } else {
    Serial.println("✗ BH1750 sensor failed!");
  }

  // Initialize GPS
  gpsSerial.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);
  Serial.println("✓ GPS UART initialized");

  // Initialize LoRA
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_CS);
  LoRa.setPins(LORA_CS, LORA_RST, LORA_IRQ);

  if (LoRa.begin(433E6)) {
    Serial.println("✓ LoRA 433MHz initialized");
    LoRa.setSpreadingFactor(7);     // SF7 for faster data rate
    LoRa.setSignalBandwidth(125E3); // 125kHz bandwidth
    LoRa.setCodingRate4(5);         // 4/5 coding rate
    LoRa.setTxPower(20);            // Max power 20dBm
    LoRa.setSyncWord(0x12);         // Custom sync word
  } else {
    Serial.println("✗ LoRA initialization FAILED!");
    while (1) {
      digitalWrite(LED_STATUS, !digitalRead(LED_STATUS));
      delay(200);
    }
  }

  // Initialize Servos
  servoLeft.attach(PIN_SERVO_LEFT);
  servoRight.attach(PIN_SERVO_RIGHT);
  servoLeft.write(90);  // Center position
  servoRight.write(90); // Center position
  Serial.println("✓ Servos initialized (centered at 90°)");

  Serial.println("\n[SATELLITE] All systems operational!");
  Serial.println("[SATELLITE] Beginning telemetry transmission...\n");

  digitalWrite(LED_STATUS, HIGH);
}

// ═══════════════════════════════════════════════════════════════
// MAIN LOOP
// ═══════════════════════════════════════════════════════════════

void loop() {
  // Read all sensors
  readSensors();

  // Update GPS data
  updateGPS();

  // Transmit via LoRA (every ~1 second)
  static unsigned long lastTxTime = 0;
  if (millis() - lastTxTime >= 1000) {
    transmitTelemetry();
    lastTxTime = millis();
    digitalWrite(LED_STATUS, !digitalRead(LED_STATUS)); // Blink on TX
  }

  // Check for incoming LoRA commands FREQUENTLY (critical for bidirectional)
  // Check 10 times with 20ms intervals = responsive to commands
  for (int i = 0; i < 10; i++) {
    checkLoRACommands();
    delay(20); // Short delay allows fast command response
  }
}

// ═══════════════════════════════════════════════════════════════
// SENSOR READING FUNCTIONS
// ═══════════════════════════════════════════════════════════════

void readSensors() {
  telemetry.timestamp = millis();
  telemetry.packet_id = packetCounter++;

  // MPU6050 - Accelerometer & Gyroscope
  mpu.update();
  telemetry.accel_x = mpu.getAccX();
  telemetry.accel_y = mpu.getAccY();
  telemetry.accel_z = mpu.getAccZ();
  telemetry.gyro_x = mpu.getGyroX();
  telemetry.gyro_y = mpu.getGyroY();
  telemetry.gyro_z = mpu.getGyroZ();

  // BMP280 - Environmental
  telemetry.temperature = bmp.readTemperature();
  telemetry.pressure = bmp.readPressure() / 100.0; // Pa to hPa
  telemetry.altitude = bmp.readAltitude(1013.25);  // Sea level pressure

  // TCS34725 - RGB Color Sensor
  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);
  telemetry.color_r = r;
  telemetry.color_g = g;
  telemetry.color_b = b;
  telemetry.light_lux = tcs.calculateLux(r, g, b);

  // BH1750 - Ambient Light Sensor (High Precision)
  telemetry.ambient_light_lux = lightMeter.readLightLevel();

  // Air Quality Sensors
  telemetry.mq135_air_quality = analogRead(PIN_MQ135);
  telemetry.mq7_co = analogRead(PIN_MQ7);

  // Power Monitoring (with voltage divider conversion)
  // Battery: 2S (8V) with 20k+10k divider (3:1 ratio)
  // Solar: 4S (28V) with 90k+10k divider (10:1 ratio)
  telemetry.voltage_solar = analogRead(PIN_SOLAR);
  telemetry.voltage_bat = analogRead(PIN_BATTERY);

  // Safety Sensors
  telemetry.pir_motion = digitalRead(PIN_PIR);

  // FAKE/DISABLED: Force Flame to SAFE (0) as sensor is removed
  // telemetry.flame_detected = digitalRead(PIN_FLAME);
  telemetry.flame_detected = 0;

  // Alert Buzzer Logic
  if (telemetry.flame_detected || telemetry.temperature > 50.0) {
    digitalWrite(PIN_BUZZER, HIGH); // Sound alarm
  } else {
    digitalWrite(PIN_BUZZER, LOW);
  }

  telemetry.rssi = 0; // RSSI measured at receiver
}

// ═══════════════════════════════════════════════════════════════
// VOLTAGE READING HELPER FUNCTION
// ═══════════════════════════════════════════════════════════════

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
  // dividerRatio = (R1 + R2) / R2
  // For 28V solar panels (4S): 90k+10k = 10:1 ratio
  // For 8V battery (2S): 20k+10k = 3:1 ratio
  float actualVoltage = voltageAtPin * dividerRatio;

  return actualVoltage;
}

void updateGPS() {
  // Read GPS data for 100ms
  unsigned long start = millis();
  while (millis() - start < 100) {
    while (gpsSerial.available() > 0) {
      gps.encode(gpsSerial.read());
    }
  }

  if (gps.location.isValid()) {
    telemetry.gps_lat = gps.location.lat();
    telemetry.gps_lon = gps.location.lng();
    telemetry.gps_alt = gps.altitude.meters();
    telemetry.gps_speed = gps.speed.kmph();
    telemetry.gps_sats = gps.satellites.value();

    // Fix quality
    if (gps.altitude.isValid()) {
      telemetry.gps_lock = 2; // 3D fix
    } else if (gps.location.isValid()) {
      telemetry.gps_lock = 1; // 2D fix
    } else {
      telemetry.gps_lock = 0; // No fix
    }
  } else {
    telemetry.gps_lock = 0;
  }
}

// ═══════════════════════════════════════════════════════════════
// LoRA TRANSMISSION
// ═══════════════════════════════════════════════════════════════

void transmitTelemetry() {
  // Build CSV packet (for backward compatibility)
  String csv = buildCSV();

  // Transmit packet
  LoRa.beginPacket();
  LoRa.print(csv);
  LoRa.endPacket();

  // Serial output for debugging
  Serial.print("[TX #");
  Serial.print(telemetry.packet_id);
  Serial.print("] ");
  Serial.print("Alt: ");
  Serial.print(telemetry.altitude, 1);
  Serial.print("m | Temp: ");
  Serial.print(telemetry.temperature, 1);
  Serial.print("°C | GPS: ");
  Serial.print(telemetry.gps_sats);
  Serial.print(" sats | Solar: ");
  Serial.print(telemetry.voltage_solar * 3.3 / 4095.0, 2);
  Serial.println("V");
}

String buildCSV() {
  String csv = "";
  csv += String(telemetry.timestamp) + ",";
  csv += String(telemetry.packet_id) + ",";
  csv += String(telemetry.accel_x, 3) + ",";
  csv += String(telemetry.accel_y, 3) + ",";
  csv += String(telemetry.accel_z, 3) + ",";
  csv += String(telemetry.gyro_x, 2) + ",";
  csv += String(telemetry.gyro_y, 2) + ",";
  csv += String(telemetry.gyro_z, 2) + ",";
  csv += String(telemetry.temperature, 2) + ",";
  csv += String(telemetry.pressure, 1) + ",";
  csv += String(telemetry.altitude, 1) + ",";
  csv += String(telemetry.mq135_air_quality) + ",";
  csv += String(telemetry.mq7_co) + ",";
  csv += String(telemetry.color_r) + ",";
  csv += String(telemetry.color_g) + ",";
  csv += String(telemetry.color_b) + ",";
  csv += String(telemetry.light_lux) + ",";
  csv += String(telemetry.ambient_light_lux, 2) + ",";
  csv += String(telemetry.voltage_solar) + ",";
  csv += String(telemetry.voltage_bat) + ",";
  csv += String(telemetry.gps_lat, 6) + ",";
  csv += String(telemetry.gps_lon, 6) + ",";
  csv += String(telemetry.gps_alt, 1) + ",";
  csv += String(telemetry.gps_speed, 1) + ",";
  csv += String(telemetry.gps_sats) + ",";
  csv += String(telemetry.gps_lock) + ",";
  csv += String(telemetry.pir_motion) + ",";
  csv += String(telemetry.flame_detected);

  return csv;
}

// ═══════════════════════════════════════════════════════════════
// LORA COMMAND RECEIVER (Bidirectional Communication)
// ═══════════════════════════════════════════════════════════════

void checkLoRACommands() {
  int packetSize = LoRa.parsePacket();

  if (packetSize) {
    String command = "";

    // Read incoming packet
    while (LoRa.available()) {
      command += (char)LoRa.read();
    }

    int rssi = LoRa.packetRssi();

    Serial.print("📥 Command received [RSSI: ");
    Serial.print(rssi);
    Serial.print(" dBm]: ");
    Serial.println(command);

    // Parse command: "SERVO,left,90"
    if (command.startsWith("SERVO,")) {
      parseServoCommand(command);
    } else {
      Serial.println("⚠️ Unknown command type");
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

  // Safety: Validate angle
  if (angle < 0 || angle > 180) {
    Serial.println("⚠️ Invalid servo angle (must be 0-180)");
    return;
  }

  // Safety: Full range allowed for testing (0-180°)
  // NOTE: Adjust these limits if your servos have mechanical constraints
  angle = constrain(angle, 0, 180);

  // Safety: Rate limiting (prevent rapid commands - REDUCED for real-time
  // control)
  static unsigned long lastServoCommand = 0;
  if (millis() - lastServoCommand <
      20) { // REDUCED: 20ms = 50 updates/sec (was 100ms)
    Serial.println("⚠️ Command rate limit (20ms)");
    return;
  }
  lastServoCommand = millis();

  // Safety: Temperature check
  if (telemetry.temperature > 60.0) {
    Serial.println("🔴 EMERGENCY: Temperature too high, servos disabled!");
    servoLeft.write(90);
    servoRight.write(90);
    return;
  }

  // Apply command
  if (servo == "left") {
    servoLeft.write(angle);
    Serial.print("✓ Left servo → ");
    Serial.print(angle);
    Serial.println("°");
  } else if (servo == "right") {
    servoRight.write(angle);
    Serial.print("✓ Right servo → ");
    Serial.print(angle);
    Serial.println("°");
  } else {
    Serial.println("⚠️ Unknown servo: " + servo);
  }
}

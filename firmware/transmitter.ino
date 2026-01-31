#include <Adafruit_BMP280.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_TCS34725.h>
#include <BH1750.h>
#include <ESP32Servo.h>
#include <LoRa.h>
#include <SPI.h>
#include <TinyGPS++.h>
#include <WiFi.h>
#include <Wire.h>
#include <esp_now.h>

// --- HARDWARE PIN DEFINITIONS (V2.0) ---
// LoRa SX1278 (433MHz)
#define SS_PIN 5
#define RST_PIN 14
#define DIO0_PIN 2

// Sensors
#define PIN_MQ135 34 // ADC1
#define PIN_MQ7 35   // ADC1
#define PIN_VOLT1 36 // Solar (VP) - ADC1
#define PIN_VOLT2 39 // Battery (VN) - ADC1
#define PIN_PIR 27   // Digital Input
#define PIN_FLAME 4  // Digital Input

// --- IONIC THRUSTER ACTUATORS ---
// Relocated to avoid conflicts
#define PIN_MOSFET_L 12
#define PIN_MOSFET_R 13
#define PIN_SERVO_L 32 // PWM
#define PIN_SERVO_R 33 // PWM

// --- GPS (NEO-6M via UART2) ---
#define RXD2 16
#define TXD2 17

// Broadcast Address for ESP-NOW (All devices)
uint8_t broadcastAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

// --- OBJECT INSTANTIATION ---
Adafruit_MPU6050 mpu;
Adafruit_BMP280 bmp; // I2C
Adafruit_TCS34725 tcs =
    Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);
BH1750 lightMeter;
TinyGPSPlus gps;
HardwareSerial gpsSerial(2); // UART2

Servo servoL;
Servo servoR;
int targetAngleL = 90;
int targetAngleR = 90;
bool safetyShutoff = false;

// --- GLOBAL VARIABLES ---
unsigned long lastSendTime = 0;
const int interval = 1000; // Send every 1 second
long packetCounter = 0;

// ESP-NOW Callback
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
  // Debug if needed
}

void setup() {
  Serial.begin(115200);
  gpsSerial.begin(9600, SERIAL_8N1, RXD2, TXD2); // GPS Startup

  Serial.println("Project CubeSat V2.0 - Dual Link Initializing...");

  // 1. Initialize WiFi for ESP-NOW
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  esp_now_register_send_cb(OnDataSent);

  esp_now_peer_info_t peerInfo;
  memcpy(peerInfo.peer_addr, broadcastAddress, 6);
  peerInfo.channel = 0;
  peerInfo.encrypt = false;
  if (esp_now_add_peer(&peerInfo) != ESP_OK)
    Serial.println("Failed to add peer");

  // 2. Initialize Actuators
  pinMode(PIN_MOSFET_L, OUTPUT);
  pinMode(PIN_MOSFET_R, OUTPUT);
  digitalWrite(PIN_MOSFET_L, LOW);
  digitalWrite(PIN_MOSFET_R, LOW);

  servoL.attach(PIN_SERVO_L);
  servoR.attach(PIN_SERVO_R);
  servoL.write(90);
  servoR.write(90);

  // 3. Initialize LoRa
  LoRa.setPins(SS_PIN, RST_PIN, DIO0_PIN);
  if (!LoRa.begin(433E6))
    Serial.println("LoRa Init Failed.");
  else
    Serial.println("LoRa Initialized.");

  // 4. Initialize I2C Sensors
  Wire.begin();
  if (!mpu.begin())
    Serial.println("MPU6050 Not Found");
  else {
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  }

  if (!bmp.begin(0x76))
    Serial.println("BMP280 Not Found");
  if (!tcs.begin())
    Serial.println("TCS34725 Not Found");
  if (!lightMeter.begin())
    Serial.println("BH1750 Not Found");

  pinMode(PIN_PIR, INPUT);
  pinMode(PIN_FLAME, INPUT);
  pinMode(PIN_MQ135, INPUT); // Analog
  pinMode(PIN_MQ7, INPUT);   // Analog
}

void setThrusters(bool leftOn, bool rightOn, int angleL, int angleR) {
  if (safetyShutoff) {
    digitalWrite(PIN_MOSFET_L, LOW);
    digitalWrite(PIN_MOSFET_R, LOW);
    return;
  }
  digitalWrite(PIN_MOSFET_L, leftOn ? HIGH : LOW);
  digitalWrite(PIN_MOSFET_R, rightOn ? HIGH : LOW);
  servoL.write(angleL);
  servoR.write(angleR);
}

void sendTelemetry() {
  String dataPacket = "";
  packetCounter++;

  // --- SENSORS ---
  sensors_event_t a, g, temp;
  if (mpu.getFilterBandwidth())
    mpu.getEvent(&a, &g, &temp);

  float alt = bmp.readAltitude(1013.25);
  float pres = bmp.readPressure(); // Pa
  float bmpTemp = bmp.readTemperature();
  float lux = lightMeter.readLightLevel();

  int mq135Val = analogRead(PIN_MQ135);
  int mq7Val = analogRead(PIN_MQ7);

  uint16_t r, gr, b, c;
  tcs.getRawData(&r, &gr, &b, &c);

  int pirState = digitalRead(PIN_PIR);
  int flameState = digitalRead(PIN_FLAME);

  int vSol = analogRead(PIN_VOLT1);
  int vBat = analogRead(PIN_VOLT2);

  // --- GPS ---
  double lat = gps.location.isValid() ? gps.location.lat() : 0.0;
  double lon = gps.location.isValid() ? gps.location.lng() : 0.0;
  double gpsAlt = gps.altitude.isValid() ? gps.altitude.meters() : 0.0;
  double speed = gps.speed.isValid() ? gps.speed.kmph() : 0.0;
  int sats = gps.satellites.isValid() ? gps.satellites.value() : 0;
  bool gpsLock = gps.location.isValid();

  // --- BUILD CSV ---
  // ID, AX, AY, AZ, GX, GY, GZ, TEMP, PRES, ALT, MQ135, MQ7, R, G, B, PIR,
  // FLAME, LUX, VSOL, VBAT, LAT, LON, GPSALT, SPEED, SATS, LOCK

  dataPacket += String(packetCounter) + ",";
  dataPacket += String(a.acceleration.x) + "," + String(a.acceleration.y) +
                "," + String(a.acceleration.z) + ",";
  dataPacket +=
      String(g.gyro.x) + "," + String(g.gyro.y) + "," + String(g.gyro.z) + ",";
  dataPacket += String(bmpTemp) + "," + String(pres) + "," + String(alt) + ",";
  dataPacket += String(mq135Val) + "," + String(mq7Val) + ",";
  dataPacket += String(r) + "," + String(gr) + "," + String(b) + ",";
  dataPacket += String(pirState) + "," + String(flameState) + ",";
  dataPacket += String(lux) + ",";
  dataPacket += String(vSol) + "," + String(vBat) + ",";

  // GPS Data
  dataPacket +=
      String(lat, 6) + "," + String(lon, 6) + "," + String(gpsAlt) + ",";
  dataPacket +=
      String(speed) + "," + String(sats) + "," + String(gpsLock ? 1 : 0);

  // 1. LoRa TX
  LoRa.beginPacket();
  LoRa.print(dataPacket);
  LoRa.endPacket();

  // 2. ESP-NOW TX
  esp_err_t result = esp_now_send(
      broadcastAddress, (uint8_t *)dataPacket.c_str(), dataPacket.length());

  Serial.print("TX V2: ");
  Serial.println(dataPacket);
}

void loop() {
  // Process GPS Data constantly
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  // Handle Emergency Shutoff Logic (Example: Flame detected)
  if (digitalRead(PIN_FLAME) == LOW) { // Active LOW
    safetyShutoff = true;
  } else {
    safetyShutoff = false;
  }

  // Demo Control Loop
  if (!safetyShutoff) {
    if (millis() % 10000 < 2000) {
      setThrusters(true, true, 45, 135); // Fire!
    } else {
      setThrusters(false, false, 90, 90); // Idle
    }
  }

  if (millis() - lastSendTime > interval) {
    lastSendTime = millis();
    sendTelemetry();
  }
}

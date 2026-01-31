/*
 * ╔═══════════════════════════════════════════════════════════════╗
 * ║  CUBESAT SIMULATOR - ESP8266/ESP32 Test Data Generator       ║
 * ║  Generates realistic random telemetry for dashboard testing  ║
 * ║  No LoRA required - WiFi AP + HTTP server only               ║
 * ╚═══════════════════════════════════════════════════════════════╝
 */

#include <ArduinoJson.h>
#include <ESP8266WebServer.h> // For ESP8266
#include <ESP8266WiFi.h>      // For ESP8266
#include <ESP8266mDNS.h>      // For ESP8266

// If using ESP32 instead, comment out above and uncomment below:
// #include <WiFi.h>
// #include <WebServer.h>
// #include <ESPmDNS.h>
// #define ESP8266WebServer WebServer

// ═══════════════════════════════════════════════════════════════
// CONFIGURATION
// ═══════════════════════════════════════════════════════════════

const char *ap_ssid = "CubeSat_GroundStation";
const char *ap_password = "satellite2024";

// ═══════════════════════════════════════════════════════════════
// SIMULATED TELEMETRY DATA
// ═══════════════════════════════════════════════════════════════

struct TelemetryData {
  uint32_t timestamp;
  uint16_t packet_id;

  // MPU6050
  float accel_x, accel_y, accel_z;
  float gyro_x, gyro_y, gyro_z;

  // BMP280
  float temperature;
  float pressure;
  float altitude;

  // Air Quality
  uint16_t mq135_air_quality;
  uint16_t mq7_co;

  // TCS34725 RGB
  uint16_t color_r, color_g, color_b;
  uint16_t light_lux;

  // BH1750
  float ambient_light_lux;

  // Power
  float voltage_solar;
  float voltage_bat;

  // GPS
  float gps_lat, gps_lon, gps_alt, gps_speed;
  uint8_t gps_sats, gps_lock;

  // Safety
  uint8_t pir_motion, flame_detected;

  // Reception
  int rssi;
  float snr;
} telemetry;

uint32_t packetsReceived = 0;
uint32_t sessionStart = 0;

ESP8266WebServer server(80);

// Simulation variables
float baseAltitude = 125.0;
float baseTemp = 25.0;
float baseLatitude = 28.613900; // Delhi coordinates
float baseLongitude = 77.209000;
uint16_t packetCounter = 0;

// ═══════════════════════════════════════════════════════════════
// SETUP
// ═══════════════════════════════════════════════════════════════

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n╔═══════════════════════════════════════╗");
  Serial.println("║   CUBESAT SIMULATOR - ESP8266        ║");
  Serial.println("║   Realistic Data Generator           ║");
  Serial.println("╚═══════════════════════════════════════╝\n");

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // LED off (inverted on ESP8266)

  // Start WiFi Access Point
  Serial.print("[WiFi] Creating Access Point: ");
  Serial.println(ap_ssid);

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ap_ssid, ap_password);

  IPAddress IP = WiFi.softAPIP();
  Serial.print("[WiFi] AP IP Address: ");
  Serial.println(IP);

  // mDNS
  if (MDNS.begin("cubesat")) {
    Serial.println("[mDNS] Accessible at: http://cubesat.local");
  }

  // Setup HTTP Routes
  setupHTTPRoutes();

  server.begin();
  Serial.println("[HTTP] Server started on port 80");

  Serial.println("\n╔═══════════════════════════════════════╗");
  Serial.println("║  TEST DASHBOARDS:                    ║");
  Serial.print("║  • Custom:  http://");
  Serial.print(IP);
  Serial.println("       ║");
  Serial.println("║  • OpenMCT: Configure to use above   ║");
  Serial.println("╚═══════════════════════════════════════╝\n");

  sessionStart = millis();

  Serial.println("[SIMULATOR] Generating realistic data...\n");

  // Initialize random seed
  randomSeed(analogRead(0));
}

// ═══════════════════════════════════════════════════════════════
// MAIN LOOP
// ═══════════════════════════════════════════════════════════════

void loop() {
  server.handleClient();
  MDNS.update();

  // Generate new telemetry every 1 second
  static unsigned long lastUpdate = 0;
  if (millis() - lastUpdate >= 1000) {
    generateTelemetry();
    lastUpdate = millis();
    packetsReceived++;

    // Blink LED
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));

    // Print to serial
    Serial.print("[SIM #");
    Serial.print(telemetry.packet_id);
    Serial.print("] Alt: ");
    Serial.print(telemetry.altitude, 1);
    Serial.print("m | Temp: ");
    Serial.print(telemetry.temperature, 1);
    Serial.print("°C | Light: ");
    Serial.print(telemetry.ambient_light_lux, 0);
    Serial.print(" lux | GPS: ");
    Serial.print(telemetry.gps_sats);
    Serial.println(" sats");
  }
}

// ═══════════════════════════════════════════════════════════════
// REALISTIC DATA GENERATION
// ═══════════════════════════════════════════════════════════════

void generateTelemetry() {
  telemetry.timestamp = millis();
  telemetry.packet_id = packetCounter++;

  // MPU6050 - Accelerometer (simulate slight vibrations)
  telemetry.accel_x = randomFloat(-0.5, 0.5);
  telemetry.accel_y = randomFloat(-0.5, 0.5);
  telemetry.accel_z = 9.81 + randomFloat(-0.2, 0.2); // Gravity ± noise

  // MPU6050 - Gyroscope (simulate rotation drift)
  telemetry.gyro_x = randomFloat(-2.0, 2.0);
  telemetry.gyro_y = randomFloat(-2.0, 2.0);
  telemetry.gyro_z = randomFloat(-1.0, 1.0);

  // BMP280 - Environmental
  baseTemp += randomFloat(-0.1, 0.1); // Slow temperature drift
  baseTemp = constrain(baseTemp, 20.0, 30.0);
  telemetry.temperature = baseTemp;

  telemetry.pressure = 1013.25 + randomFloat(-5.0, 5.0);

  baseAltitude += randomFloat(-0.5, 0.5); // Altitude drift
  baseAltitude = constrain(baseAltitude, 100.0, 250.0);
  telemetry.altitude = baseAltitude;

  // Air Quality (vary between safe and moderate levels)
  telemetry.mq135_air_quality = random(300, 600);
  telemetry.mq7_co = random(50, 200);

  // TCS34725 - RGB Color Sensor (simulate sunlight)
  telemetry.color_r = random(25000, 35000);
  telemetry.color_g = random(28000, 38000);
  telemetry.color_b = random(20000, 30000);
  telemetry.light_lux = random(10000, 20000);

  // BH1750 - High precision ambient light
  static float ambientLight = 5000.0;
  ambientLight += randomFloat(-200, 200);
  ambientLight = constrain(ambientLight, 1000.0, 15000.0);
  telemetry.ambient_light_lux = ambientLight;

  // Power (simulate solar charging cycle)
  static float solarVolt = 2.5;
  solarVolt += randomFloat(-0.05, 0.1); // Slight increase (charging)
  solarVolt = constrain(solarVolt, 1.5, 3.3);
  telemetry.voltage_solar = solarVolt;

  static float batteryVolt = 3.7;
  batteryVolt += randomFloat(-0.02, 0.03); // Slight charging
  batteryVolt = constrain(batteryVolt, 3.3, 4.2);
  telemetry.voltage_bat = batteryVolt;

  // GPS (simulate slow movement)
  static float latDrift = 0.0;
  static float lonDrift = 0.0;
  latDrift += randomFloat(-0.00005, 0.00005);
  lonDrift += randomFloat(-0.00005, 0.00005);
  telemetry.gps_lat = baseLatitude + latDrift;
  telemetry.gps_lon = baseLongitude + lonDrift;
  telemetry.gps_alt = baseAltitude + randomFloat(-5.0, 5.0);
  telemetry.gps_speed = randomFloat(0.0, 5.0); // 0-5 km/h
  telemetry.gps_sats = random(6, 12);          // 6-11 satellites
  telemetry.gps_lock = 2;                      // 3D fix

  // Safety sensors (occasional triggers)
  telemetry.pir_motion = (random(100) < 5) ? 1 : 0; // 5% chance
  telemetry.flame_detected = 0; // No fire (change to 1 to test alerts!)

  // Link quality (simulate varying signal)
  static int rssiValue = -65;
  rssiValue += random(-3, 3);
  rssiValue = constrain(rssiValue, -90, -50);
  telemetry.rssi = rssiValue;
  telemetry.snr = 9.0 + randomFloat(-1.0, 1.0);
}

float randomFloat(float min, float max) {
  return min + (random(0, 10000) / 10000.0) * (max - min);
}

// ═══════════════════════════════════════════════════════════════
// HTTP SERVER ROUTES
// ═══════════════════════════════════════════════════════════════

void setupHTTPRoutes() {
  server.on("/telemetry", HTTP_GET, handleTelemetry);
  server.on("/stats", HTTP_GET, handleStats);
  server.on("/health", HTTP_GET, handleHealth);
  server.on("/telemetry", HTTP_OPTIONS, handleCORS);
  server.on("/stats", HTTP_OPTIONS, handleCORS);
  server.on("/", HTTP_GET, handleRoot);
  server.onNotFound(handle404);
}

void handleTelemetry() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");

  StaticJsonDocument<1024> doc;

  doc["timestamp"] = telemetry.timestamp;
  doc["packet_id"] = telemetry.packet_id;

  // MPU6050
  doc["accel_x"] = serialized(String(telemetry.accel_x, 3));
  doc["accel_y"] = serialized(String(telemetry.accel_y, 3));
  doc["accel_z"] = serialized(String(telemetry.accel_z, 3));
  doc["gyro_x"] = serialized(String(telemetry.gyro_x, 2));
  doc["gyro_y"] = serialized(String(telemetry.gyro_y, 2));
  doc["gyro_z"] = serialized(String(telemetry.gyro_z, 2));

  // BMP280
  doc["temperature"] = serialized(String(telemetry.temperature, 2));
  doc["pressure"] = serialized(String(telemetry.pressure, 1));
  doc["altitude"] = serialized(String(telemetry.altitude, 1));

  // Air Quality
  doc["mq135_air_quality"] = telemetry.mq135_air_quality;
  doc["mq7_co"] = telemetry.mq7_co;

  // RGB Sensor
  doc["color_r"] = telemetry.color_r;
  doc["color_g"] = telemetry.color_g;
  doc["color_b"] = telemetry.color_b;
  doc["light_lux"] = telemetry.light_lux;

  // BH1750
  doc["ambient_light_lux"] = serialized(String(telemetry.ambient_light_lux, 1));

  // Power
  doc["voltage_solar"] = serialized(String(telemetry.voltage_solar, 2));
  doc["voltage_bat"] = serialized(String(telemetry.voltage_bat, 2));

  // GPS
  doc["gps_lat"] = serialized(String(telemetry.gps_lat, 6));
  doc["gps_lon"] = serialized(String(telemetry.gps_lon, 6));
  doc["gps_alt"] = serialized(String(telemetry.gps_alt, 1));
  doc["gps_speed"] = serialized(String(telemetry.gps_speed, 1));
  doc["gps_sats"] = telemetry.gps_sats;
  doc["gps_lock"] = telemetry.gps_lock;

  // Safety
  doc["pir_motion"] = telemetry.pir_motion;
  doc["flame_detected"] = telemetry.flame_detected;

  // Signal Quality
  doc["rssi"] = telemetry.rssi;
  doc["snr"] = serialized(String(telemetry.snr, 1));

  // OpenMCT timestamp
  doc["openmct_timestamp"] = millis();

  String response;
  serializeJson(doc, response);

  server.send(200, "application/json", response);
}

void handleStats() {
  server.sendHeader("Access-Control-Allow-Origin", "*");

  StaticJsonDocument<512> doc;

  doc["packets_received"] = packetsReceived;
  doc["packets_lost"] = 0; // Simulator never loses packets
  doc["session_duration"] = (millis() - sessionStart) / 1000;
  doc["last_packet_age"] = 0;

  float packetRate =
      packetsReceived > 0
          ? packetsReceived / ((millis() - sessionStart) / 1000.0)
          : 0;
  doc["packet_rate"] = serialized(String(packetRate, 2));
  doc["loss_rate"] = serialized(String(0.0, 2));

  String response;
  serializeJson(doc, response);

  server.send(200, "application/json", response);
}

void handleHealth() {
  server.sendHeader("Access-Control-Allow-Origin", "*");

  StaticJsonDocument<256> doc;
  doc["status"] = "operational";
  doc["uptime"] = millis() / 1000;
  doc["simulator"] = true;
  doc["wifi_clients"] = WiFi.softAPgetStationNum();
  doc["last_packet"] = 0;

  String response;
  serializeJson(doc, response);

  server.send(200, "application/json", response);
}

void handleCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.send(204);
}

void handleRoot() {
  String html = R"(
<!DOCTYPE html>
<html>
<head>
  <title>CubeSat Simulator</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      background: #1a1d23;
      color: #e6e8eb;
      padding: 40px;
      text-align: center;
    }
    h1 { color: #4a90e2; }
    .card {
      background: #242830;
      border: 1px solid #2f3542;
      border-radius: 8px;
      padding: 20px;
      margin: 20px auto;
      max-width: 600px;
      text-align: left;
    }
    a {
      color: #4a90e2;
      text-decoration: none;
      font-weight: bold;
    }
    code {
      background: #1a1d23;
      padding: 2px 8px;
      border-radius: 4px;
    }
    .badge {
      background: #27ae60;
      padding: 4px 12px;
      border-radius: 4px;
      font-size: 12px;
      font-weight: bold;
    }
  </style>
</head>
<body>
  <h1>🛰️ CubeSat Simulator <span class="badge">TESTING MODE</span></h1>
  <div class="card">
    <h2>Available Endpoints:</h2>
    <ul>
      <li><a href="/telemetry">/telemetry</a> - Real-time JSON data (simulated)</li>
      <li><a href="/stats">/stats</a> - Session statistics</li>
      <li><a href="/health">/health</a> - System health</li>
    </ul>
  </div>
  <div class="card">
    <h2>Dashboard Access:</h2>
    <p>This simulator generates realistic random data for testing.</p>
    <code>http://)" +
                WiFi.softAPIP().toString() + R"(</code>
    <p>Configure NASA OpenMCT to use endpoint above.</p>
  </div>
  <div class="card">
    <h2>Statistics:</h2>
    <p>Packets Generated: <span id="rx">0</span></p>
    <p>Simulated RSSI: <span id="rssi">--</span> dBm</p>
  </div>
  <script>
    setInterval(() => {
      fetch('/stats').then(r => r.json()).then(d => {
        document.getElementById('rx').innerText = d.packets_received;
      });
      fetch('/telemetry').then(r => r.json()).then(d => {
        document.getElementById('rssi').innerText = d.rssi;
      });
    }, 1000);
  </script>
</body>
</html>
)";

  server.send(200, "text/html", html);
}

void handle404() { server.send(404, "text/plain", "Endpoint not found"); }

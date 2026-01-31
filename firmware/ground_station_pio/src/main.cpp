/*
 * ╔═══════════════════════════════════════════════════════════════╗
 * ║  GROUND STATION RECEIVER - ESP32 LoRA HTTP Server             ║
 * ║  Receives CubeSat telemetry and serves via HTTP/WebSocket    ║
 * ║  Compatible with: Custom Dashboard + NASA OpenM

CT            ║
 * ╚═══════════════════════════════════════════════════════════════╝
 */

#include <ArduinoJson.h>
#include <ESPmDNS.h>
#include <LoRa.h>
#include <SPI.h>
#include <WebServer.h>
#include <WiFi.h>

// ═══════════════════════════════════════════════════════════════
// CONFIGURATION
// ═══════════════════════════════════════════════════════════════

// WiFi Station Settings (Connect to YOUR WiFi)
const char *wifi_ssid = "WiFi";
const char *wifi_password = "wordpass";

// LoRA SX1278 Pins
#define LORA_SCK 5
#define LORA_MISO 19
#define LORA_MOSI 27
#define LORA_CS 18
#define LORA_RST 14
#define LORA_IRQ 26

// Status LED
#define LED_STATUS 2
#define LED_RX 4

// ═══════════════════════════════════════════════════════════════
// TELEMETRY DATA STRUCTURE
// ═══════════════════════════════════════════════════════════════

struct TelemetryData {
  uint32_t timestamp;
  uint16_t packet_id;

  // MPU6050
  float accel_x, accel_y, accel_z;
  float gyro_x, gyro_y, gyro_z;

  // BMP280
  float temperature, pressure, altitude;

  // Air Quality
  uint16_t mq135_air_quality, mq7_co;

  // TCS34725 RGB
  uint16_t color_r, color_g, color_b, light_lux;

  // BH1750
  float ambient_light_lux;

  // Power
  uint16_t voltage_solar, voltage_bat;

  // GPS
  float gps_lat, gps_lon, gps_alt, gps_speed;
  uint8_t gps_sats, gps_lock;

  // Safety
  uint8_t pir_motion, flame_detected;

  // Reception
  int rssi;
  float snr;
  uint32_t last_update;
} telemetry;

// Statistics
uint32_t packetsReceived = 0;
uint32_t packetsLost = 0;
uint32_t sessionStart = 0;

WebServer server(80);

// ═══════════════════════════════════════════════════════════════
// FUNCTION DECLARATIONS
// ═══════════════════════════════════════════════════════════════

void receivePacket();
void parseCSV(String csv);
void setupHTTPRoutes();
void handleTelemetry();
void handleStats();
void handleHealth();
void handleCORS();
void handleRoot();
void handle404();
void handleServoControl();

// ═══════════════════════════════════════════════════════════════
// SETUP
// ═══════════════════════════════════════════════════════════════

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n╔═══════════════════════════════════════╗");
  Serial.println("║   CUBESAT GROUND STATION RECEIVER    ║");
  Serial.println("║   ESP32 LoRA + HTTP Server           ║");
  Serial.println("╚═══════════════════════════════════════╝\n");

  // LEDs
  pinMode(LED_STATUS, OUTPUT);
  pinMode(LED_RX, OUTPUT);
  digitalWrite(LED_STATUS, LOW);
  digitalWrite(LED_RX, LOW);

  // Initialize LoRA
  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_CS);
  LoRa.setPins(LORA_CS, LORA_RST, LORA_IRQ);

  if (LoRa.begin(433E6)) {
    Serial.println("✓ LoRA 433MHz initialized");
    LoRa.setSpreadingFactor(7);
    LoRa.setSignalBandwidth(125E3);
    LoRa.setCodingRate4(5);
    LoRa.setSyncWord(0x12);
  } else {
    Serial.println("✗ LoRA initialization FAILED!");
    while (1) {
      digitalWrite(LED_STATUS, !digitalRead(LED_STATUS));
      delay(200);
    }
  }

  // Initialize WiFi (Station Mode)
  Serial.print("[WiFi] Connecting to ");
  Serial.print(wifi_ssid);
  Serial.println("...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(wifi_ssid, wifi_password);

  int timeout = 20;
  while (WiFi.status() != WL_CONNECTED && timeout > 0) {
    delay(1000);
    Serial.print(".");
    timeout--;
  }

  IPAddress currentIP;
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✓ WiFi connected!");
    currentIP = WiFi.localIP();
    Serial.print("✓ IP Address: ");
    Serial.println(currentIP);

    if (MDNS.begin("cubesat")) {
      Serial.println("✓ mDNS: cubesat.local");
      MDNS.addService("http", "tcp", 80);
    }
  } else {
    Serial.println("\n✗ WiFi connection FAILED!");
    Serial.println("  Check SSID and password");
    currentIP = IPAddress(0, 0, 0, 0);
  }

  setupHTTPRoutes();
  server.begin();
  Serial.println("[HTTP] Server started on port 80");

  Serial.println("\n╔═══════════════════════════════════════╗");
  Serial.println("║  DASHBOARDS:                         ║");
  Serial.print("║  • Custom:  http://");
  Serial.print(currentIP);
  Serial.println("     ║");
  Serial.print("║  • OpenMCT: http://");
  Serial.print(currentIP);
  Serial.println("/openmct ║");
  Serial.println("╚═══════════════════════════════════════╝\n");

  sessionStart = millis();
  digitalWrite(LED_STATUS, HIGH);
  Serial.println("[RECEIVER] Ready!\n");
}

// ═══════════════════════════════════════════════════════════════
// MAIN LOOP
// ═══════════════════════════════════════════════════════════════

void loop() {
  server.handleClient();

  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    receivePacket();
  }
}

// ═══════════════════════════════════════════════════════════════
// LoRA RECEPTION
// ═══════════════════════════════════════════════════════════════

void receivePacket() {
  digitalWrite(LED_RX, HIGH);

  String packet = "";
  while (LoRa.available()) {
    packet += (char)LoRa.read();
  }

  telemetry.rssi = LoRa.packetRssi();
  telemetry.snr = LoRa.packetSnr();
  telemetry.last_update = millis();

  parseCSV(packet);
  packetsReceived++;

  static uint16_t lastPacketID = 0;
  if (telemetry.packet_id > lastPacketID + 1) {
    packetsLost += (telemetry.packet_id - lastPacketID - 1);
  }
  lastPacketID = telemetry.packet_id;

  Serial.print("[RX #");
  Serial.print(telemetry.packet_id);
  Serial.print("] RSSI: ");
  Serial.print(telemetry.rssi);
  Serial.print(" dBm | Alt: ");
  Serial.print(telemetry.altitude, 1);
  Serial.println("m");

  digitalWrite(LED_RX, LOW);
}

void parseCSV(String csv) {
  int lastComma = -1;
  int field = 0;

  for (int i = 0; i <= csv.length(); i++) {
    if (i == csv.length() || csv.charAt(i) == ',') {
      String value = csv.substring(lastComma + 1, i);

      switch (field) {
      case 0:
        telemetry.timestamp = value.toInt();
        break;
      case 1:
        telemetry.packet_id = value.toInt();
        break;
      case 2:
        telemetry.accel_x = value.toFloat();
        break;
      case 3:
        telemetry.accel_y = value.toFloat();
        break;
      case 4:
        telemetry.accel_z = value.toFloat();
        break;
      case 5:
        telemetry.gyro_x = value.toFloat();
        break;
      case 6:
        telemetry.gyro_y = value.toFloat();
        break;
      case 7:
        telemetry.gyro_z = value.toFloat();
        break;
      case 8:
        telemetry.temperature = value.toFloat();
        break;
      case 9:
        telemetry.pressure = value.toFloat();
        break;
      case 10:
        telemetry.altitude = value.toFloat();
        break;
      case 11:
        telemetry.mq135_air_quality = value.toInt();
        break;
      case 12:
        telemetry.mq7_co = value.toInt();
        break;
      case 13:
        telemetry.color_r = value.toInt();
        break;
      case 14:
        telemetry.color_g = value.toInt();
        break;
      case 15:
        telemetry.color_b = value.toInt();
        break;
      case 16:
        telemetry.light_lux = value.toInt();
        break;
      case 17:
        telemetry.ambient_light_lux = value.toFloat();
        break;
      case 18:
        telemetry.voltage_solar = value.toInt();
        break;
      case 19:
        telemetry.voltage_bat = value.toInt();
        break;
      case 20:
        telemetry.gps_lat = value.toFloat();
        break;
      case 21:
        telemetry.gps_lon = value.toFloat();
        break;
      case 22:
        telemetry.gps_alt = value.toFloat();
        break;
      case 23:
        telemetry.gps_speed = value.toFloat();
        break;
      case 24:
        telemetry.gps_sats = value.toInt();
        break;
      case 25:
        telemetry.gps_lock = value.toInt();
        break;
      case 26:
        telemetry.pir_motion = value.toInt();
        break;
      case 27:
        telemetry.flame_detected = value.toInt();
        break;
      }

      lastComma = i;
      field++;
    }
  }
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
  server.on("/servo", HTTP_OPTIONS, handleCORS);
  server.on("/servo", HTTP_POST, handleServoControl);
  server.on("/", HTTP_GET, handleRoot);
  server.onNotFound(handle404);
}

void handleTelemetry() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");

  StaticJsonDocument<1024> doc;

  doc["timestamp"] = telemetry.timestamp;
  doc["packet_id"] = telemetry.packet_id;
  doc["accel_x"] = serialized(String(telemetry.accel_x, 3));
  doc["accel_y"] = serialized(String(telemetry.accel_y, 3));
  doc["accel_z"] = serialized(String(telemetry.accel_z, 3));
  doc["gyro_x"] = serialized(String(telemetry.gyro_x, 2));
  doc["gyro_y"] = serialized(String(telemetry.gyro_y, 2));
  doc["gyro_z"] = serialized(String(telemetry.gyro_z, 2));
  doc["temperature"] = serialized(String(telemetry.temperature, 2));
  doc["pressure"] = serialized(String(telemetry.pressure, 1));
  doc["altitude"] = serialized(String(telemetry.altitude, 1));
  doc["mq135_air_quality"] = telemetry.mq135_air_quality;
  doc["mq7_co"] = telemetry.mq7_co;
  doc["color_r"] = telemetry.color_r;
  doc["color_g"] = telemetry.color_g;
  doc["color_b"] = telemetry.color_b;
  doc["light_lux"] = telemetry.light_lux;
  doc["ambient_light_lux"] = serialized(String(telemetry.ambient_light_lux, 1));
  doc["voltage_solar"] =
      serialized(String((telemetry.voltage_solar * 3.3 / 4095.0) * 11.0, 2));
  doc["voltage_bat"] =
      serialized(String((telemetry.voltage_bat * 3.3 / 4095.0) * 3.0, 2));
  doc["gps_lat"] = serialized(String(telemetry.gps_lat, 6));
  doc["gps_lon"] = serialized(String(telemetry.gps_lon, 6));
  doc["gps_alt"] = serialized(String(telemetry.gps_alt, 1));
  doc["gps_speed"] = serialized(String(telemetry.gps_speed, 1));
  doc["gps_sats"] = telemetry.gps_sats;
  doc["gps_lock"] = telemetry.gps_lock;
  doc["pir_motion"] = telemetry.pir_motion;
  doc["flame_detected"] = telemetry.flame_detected;
  doc["rssi"] = telemetry.rssi;
  doc["snr"] = serialized(String(telemetry.snr, 1));
  doc["openmct_timestamp"] = millis();

  String response;
  serializeJson(doc, response);
  server.send(200, "application/json", response);
}

void handleStats() {
  server.sendHeader("Access-Control-Allow-Origin", "*");

  StaticJsonDocument<512> doc;
  doc["packets_received"] = packetsReceived;
  doc["packets_lost"] = packetsLost;
  doc["session_duration"] = (millis() - sessionStart) / 1000;
  doc["last_packet_age"] = (millis() - telemetry.last_update) / 1000;

  float packetRate =
      packetsReceived > 0
          ? packetsReceived / ((millis() - sessionStart) / 1000.0)
          : 0;
  doc["packet_rate"] = serialized(String(packetRate, 2));

  float lossRate =
      (packetsReceived + packetsLost) > 0
          ? (packetsLost / (float)(packetsReceived + packetsLost)) * 100
          : 0;
  doc["loss_rate"] = serialized(String(lossRate, 2));

  String response;
  serializeJson(doc, response);
  server.send(200, "application/json", response);
}

void handleHealth() {
  server.sendHeader("Access-Control-Allow-Origin", "*");

  StaticJsonDocument<256> doc;
  doc["status"] = "operational";
  doc["uptime"] = millis() / 1000;
  doc["lora_initialized"] = true;
  doc["wifi_connected"] = WiFi.status() == WL_CONNECTED;
  doc["last_packet"] = (millis() - telemetry.last_update) / 1000;

  String response;
  serializeJson(doc, response);
  server.send(200, "application/json", response);
}

void handleCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.send(204);
}

void handleServoControl() {
  server.sendHeader("Access-Control-Allow-Origin", "*");

  if (server.hasArg("plain")) {
    String body = server.arg("plain");
    StaticJsonDocument<256> doc;
    deserializeJson(doc, body);

    String servo = doc["servo"];
    int angle = doc["angle"];

    // Send LoRA command to satellite (format: SERVO,left,90)
    servo.toLowerCase(); // Convert to lowercase
    String cmd = "SERVO," + servo + "," + String(angle);
    LoRa.beginPacket();
    LoRa.print(cmd);
    LoRa.endPacket();

    Serial.print("[CMD] Sent: ");
    Serial.println(cmd);

    server.send(200, "application/json",
                "{\"status\":\"sent\",\"command\":\"" + cmd + "\"}");
  } else {
    server.send(400, "application/json", "{\"error\":\"no data\"}");
  }
}

void handleRoot() {
  String html = R"(
<!DOCTYPE html>
<html>
<head>
  <title>CubeSat Ground Station</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { 
      font-family: Arial, sans-serif; 
      background: #1a1d23; 
      color: #e6e8eb; 
      padding: 20px;
      text-align: center;
    }
    h1 { color: #4a90e2; margin: 20px 0; }
    .card {
      background: #242830;
      border: 1px solid #2f3542;
      border-radius: 8px;
      padding: 20px;
      margin: 20px auto;
      max-width: 600px;
    }
    .status { 
      color: #2ecc71; 
      font-size: 18px;
      margin: 10px 0;
    }
    a {
      color: #4a90e2;
      text-decoration: none;
      display: inline-block;
      margin: 10px;
      padding: 10px 20px;
      border: 1px solid #4a90e2;
      border-radius: 5px;
    }
    a:hover { background: #4a90e2; color: #fff; }
  </style>
</head>
<body>
  <h1>📡 CubeSat Ground Station</h1>
  <div class="card">
    <div class="status">✓ System Online</div>
    <p>ESP32 LoRA Receiver + HTTP Server</p>
    <p>WiFi: <strong>Connected</strong></p>
    <p>LoRA: <strong>433MHz Ready</strong></p>
  </div>
  <div class="card">
    <h2>🔗 Quick Links</h2>
    <a href="/telemetry">📊 Telemetry JSON</a>
    <a href="/stats">📈 Statistics</a>
    <a href="/health">❤️ Health</a>
  </div>
  <div class="card">
    <p style="color: #7f8c8d; font-size: 12px;">
      Ground Station Receiver v2.0<br>
      Bidirectional LoRA + WiFi Station Mode
    </p>
  </div>
</body>
</html>
)";

  server.send(200, "text/html", html);
}

void handle404() { server.send(404, "text/plain", "Endpoint not found"); }

/*
 * ╔═══════════════════════════════════════════════════════════════╗
 * ║  GROUND STATION RECEIVER - ESP32 LoRA HTTP Server             ║
 * ║  Receives CubeSat telemetry and serves via HTTP/WebSocket    ║
 * ║  Compatible with: Custom Dashboard + NASA OpenMCT            ║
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
// Change these to your home/phone WiFi credentials
const char *wifi_ssid = "WiFi";         // Your WiFi network
const char *wifi_password = "wordpass"; // Your WiFi password

// LoRA SX1278 Pins
#define LORA_SCK 5
#define LORA_MISO 19
#define LORA_MOSI 27
#define LORA_CS 18
#define LORA_RST 14
#define LORA_IRQ 26

// Status LED
#define LED_STATUS 2
#define LED_RX 4 // Blinks on packet reception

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
  float temperature;
  float pressure;
  float altitude;

  // Air Quality
  uint16_t mq135_air_quality;
  uint16_t mq7_co;

  // TCS34725 RGB
  uint16_t color_r, color_g, color_b;
  uint16_t light_lux;

  // BH1750 Ambient Light
  float ambient_light_lux;

  // Power
  uint16_t voltage_solar;
  uint16_t voltage_bat;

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
    LoRa.setSyncWord(0x12); // Match transmitter
  } else {
    Serial.println("✗ LoRA initialization FAILED!");
    while (1) {
      digitalWrite(LED_STATUS, !digitalRead(LED_STATUS));
      delay(200);
    }
  }

  // Initialize WiFi (Station Mode - Connect to existing network)
  Serial.print("[WiFi] Connecting to ");
  Serial.print(wifi_ssid);
  Serial.println("...");

  WiFi.mode(WIFI_STA); // Station mode (not Access Point)
  WiFi.begin(wifi_ssid, wifi_password);

  // Wait for connection (timeout after 20 seconds)
  int timeout = 20;
  while (WiFi.status() != WL_CONNECTED && timeout > 0) {
    delay(1000);
    Serial.print(".");
    timeout--;
  }

  IPAddress currentIP; // Declare IP outside the if block for broader scope
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✓ WiFi connected!");
    currentIP = WiFi.localIP();
    Serial.print("✓ IP Address: ");
    Serial.println(currentIP);

    // Setup mDNS
    if (MDNS.begin("cubesat")) {
      Serial.println("✓ mDNS responder started: cubesat.local");
      MDNS.addService("http", "tcp", 80);
    }
  } else {
    Serial.println("\n✗ WiFi connection FAILED!");
    Serial.println("  Check SSID and password in code");
    Serial.println("  Continuing with LoRA only...");
    // Continue anyway - LoRA will still work
    currentIP =
        IPAddress(0, 0, 0, 0); // Set to a default invalid IP if not connected
  }

  // Setup HTTP Routes
  setupHTTPRoutes();

  server.begin();
  Serial.println("[HTTP] Server started on port 80");

  Serial.println("\n╔═══════════════════════════════════════╗");
  Serial.println("║  DASHBOARDS:                         ║");
  Serial.println("║  • Custom:  http://");
  Serial.print("║             ");
  Serial.print(currentIP);
  Serial.println("        ║");
  Serial.println("║  • OpenMCT: http://");
  Serial.print("║             ");
  Serial.print(currentIP);
  Serial.println("/openmct ║");
  Serial.println("╚═══════════════════════════════════════╝\n");

  sessionStart = millis();
  digitalWrite(LED_STATUS, HIGH);

  Serial.println("[RECEIVER] Ready to receive telemetry...\n");
}

// ═══════════════════════════════════════════════════════════════
// MAIN LOOP
// ═══════════════════════════════════════════════════════════════

void loop() {
  // Handle HTTP requests
  server.handleClient();

  // Check for LoRA packets
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    receivePacket();
  }
}

// ═══════════════════════════════════════════════════════════════
// LoRA PACKET RECEPTION
// ═══════════════════════════════════════════════════════════════

void receivePacket() {
  digitalWrite(LED_RX, HIGH);

  String packet = "";
  while (LoRa.available()) {
    packet += (char)LoRa.read();
  }

  // Get signal quality
  telemetry.rssi = LoRa.packetRssi();
  telemetry.snr = LoRa.packetSnr();
  telemetry.last_update = millis();

  // Parse CSV packet
  parseCSV(packet);

  // Statistics
  packetsReceived++;

  // Check for packet loss
  static uint16_t lastPacketID = 0;
  if (telemetry.packet_id > lastPacketID + 1) {
    packetsLost += (telemetry.packet_id - lastPacketID - 1);
  }
  lastPacketID = telemetry.packet_id;

  // Serial output
  Serial.print("[RX #");
  Serial.print(telemetry.packet_id);
  Serial.print("] RSSI: ");
  Serial.print(telemetry.rssi);
  Serial.print(" dBm | SNR: ");
  Serial.print(telemetry.snr, 1);
  Serial.print(" dB | Alt: ");
  Serial.print(telemetry.altitude, 1);
  Serial.print("m | Temp: ");
  Serial.print(telemetry.temperature, 1);
  Serial.println("°C");

  digitalWrite(LED_RX, LOW);
}

void parseCSV(String csv) {
  int idx = 0;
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
  // Main telemetry endpoint (JSON for both dashboards)
  server.on("/telemetry", HTTP_GET, handleTelemetry);

  // Statistics endpoint
  server.on("/stats", HTTP_GET, handleStats);

  // Health check
  server.on("/health", HTTP_GET, handleHealth);

  // CORS preflight
  server.on("/telemetry", HTTP_OPTIONS, handleCORS);
  server.on("/stats", HTTP_OPTIONS, handleCORS);
  server.on("/servo", HTTP_OPTIONS, handleCORS);

  // Servo control endpoint (bidirectional)
  server.on("/servo", HTTP_POST, handleServoControl);

  // Root page
  server.on("/", HTTP_GET, handleRoot);

  // 404 handler
  server.onNotFound(handle404);
}

void handleTelemetry() {
  // CORS headers for OpenMCT
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");

  // Build JSON response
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

  // BH1750 Ambient Light
  doc["ambient_light_lux"] = serialized(String(telemetry.ambient_light_lux, 1));

  // Power (convert ADC to voltage)
  doc["voltage_solar"] =
      serialized(String(telemetry.voltage_solar * 3.3 / 4095.0, 2));
  doc["voltage_bat"] =
      serialized(String(telemetry.voltage_bat * 3.3 / 4095.0, 2));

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

  // OpenMCT timestamp format (milliseconds since epoch)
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
  doc["session_duration"] = (millis() - sessionStart) / 1000; // seconds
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
  doc["wifi_clients"] = WiFi.softAPgetStationNum();
  doc["last_packet"] = (millis() - telemetry.last_update) / 1000;

  String response;
  serializeJson(doc, response);

  server.send(200, "application/json", response);
}

void handleCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.send(204); // No content
}

void handleRoot() {
  String html = R"(
<!DOCTYPE html>
<html>
<head>
  <title>CubeSat Ground Station</title>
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
  </style>
</head>
<body>
  <h1>🛰️ CubeSat Ground Station</h1>
  <div class="card">
    <h2>Available Endpoints:</h2>
    <ul>
      <li><a href="/telemetry">/telemetry</a> - Real-time JSON data</li>
      <li><a href="/stats">/stats</a> - Session statistics</li>
      <li><a href="/health">/health</a> - System health</li>
    </ul>
  </div>
  <div class="card">
    <h2>Dashboard Access:</h2>
    <p>Open your professional dashboard at:</p>
    <code>http://)" +
                WiFi.softAPIP().toString() +
                R"(</code>
    <p>Or use NASA OpenMCT plugin with this server IP</p>
  </div>
  <div class="card">
    <h2>Statistics:</h2>
    <p>Packets Received: <span id="rx">0</span></p>
    <p>Signal Strength: <span id="rssi">--</span> dBm</p>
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

// ═══════════════════════════════════════════════════════════════
// SERVO CONTROL HANDLER (Bidirectional)
// ═══════════════════════════════════════════════════════════════

void handleServoControl() {
  // CORS headers
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");

  // Parse JSON body
  String body = server.arg("plain");

  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, body);

  if (error) {
    server.send(400, "application/json",
                "{\"status\":\"error\",\"message\":\"Invalid JSON\"}");
    Serial.println("⚠️ Servo command: Invalid JSON");
    return;
  }

  // Extract servo and angle
  const char *servo = doc["servo"]; // "left" or "right"
  int angle = doc["angle"];         // 0-180

  // Validate
  if (!servo || angle < 0 || angle > 180) {
    server.send(400, "application/json",
                "{\"status\":\"error\",\"message\":\"Invalid servo or "
                "angle\"}");
    Serial.println("⚠️ Servo command: Invalid parameters");
    return;
  }

  // Build LoRA command: "SERVO,left,90"
  String loraCommand = "SERVO," + String(servo) + "," + String(angle);

  // Send via LoRA
  LoRa.beginPacket();
  LoRa.print(loraCommand);
  LoRa.endPacket();

  Serial.print("📤 Sending servo command: ");
  Serial.println(loraCommand);

  // Respond to HTTP request
  String response = "{\"status\":\"ok\",\"servo\":\"" + String(servo) +
                    "\",\"angle\":" + String(angle) + "}";
  server.send(200, "application/json", response);

  // Blink RX LED to indicate command sent
  digitalWrite(LED_RX, HIGH);
  delay(50);
  digitalWrite(LED_RX, LOW);
}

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
  // Main telemetry endpoint (JSON for both dashboards)
  server.on("/telemetry", HTTP_GET, handleTelemetry);

  // Statistics endpoint
  server.on("/stats", HTTP_GET, handleStats);

  // Health check
  server.on("/health", HTTP_GET, handleHealth);

  // CORS preflight
  server.on("/telemetry", HTTP_OPTIONS, handleCORS);
  server.on("/stats", HTTP_OPTIONS, handleCORS);
  server.on("/servo", HTTP_OPTIONS, handleCORS);

  // Servo control endpoint (bidirectional)
  server.on("/servo", HTTP_POST, handleServoControl);

  // Root page
  server.on("/", HTTP_GET, handleRoot);

  // 404 handler
  server.onNotFound(handle404);
}

void handleTelemetry() {
  // CORS headers for OpenMCT
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");

  // Build JSON response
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

  // BH1750 Ambient Light
  doc["ambient_light_lux"] = serialized(String(telemetry.ambient_light_lux, 1));

  // Power (convert ADC to voltage)
  doc["voltage_solar"] =
      serialized(String(telemetry.voltage_solar * 3.3 / 4095.0, 2));
  doc["voltage_bat"] =
      serialized(String(telemetry.voltage_bat * 3.3 / 4095.0, 2));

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

  // OpenMCT timestamp format (milliseconds since epoch)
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
  doc["session_duration"] = (millis() - sessionStart) / 1000; // seconds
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
  doc["wifi_clients"] = WiFi.softAPgetStationNum();
  doc["last_packet"] = (millis() - telemetry.last_update) / 1000;

  String response;
  serializeJson(doc, response);

  server.send(200, "application/json", response);
}

void handleCORS() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.send(204); // No content
}

void handleRoot() {
  String html = R"(
<!DOCTYPE html>
<html>
<head>
  <title>CubeSat Ground Station</title>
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
  </style>
</head>
<body>
  <h1>🛰️ CubeSat Ground Station</h1>
  <div class="card">
    <h2>Available Endpoints:</h2>
    <ul>
      <li><a href="/telemetry">/telemetry</a> - Real-time JSON data</li>
      <li><a href="/stats">/stats</a> - Session statistics</li>
      <li><a href="/health">/health</a> - System health</li>
    </ul>
  </div>
  <div class="card">
    <h2>Dashboard Access:</h2>
    <p>Open your professional dashboard at:</p>
    <code>http://)" +
                WiFi.softAPIP().toString() + R"(</code>
    <p>Or use NASA OpenMCT plugin with this server IP</p>
  </div>
  <div class="card">
    <h2>Statistics:</h2>
    <p>Packets Received: <span id="rx">0</span></p>
    <p>Signal Strength: <span id="rssi">--</span> dBm</p>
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

// ═══════════════════════════════════════════════════════════════
// SERVO CONTROL HANDLER (Bidirectional)
// ═══════════════════════════════════════════════════════════════

void handleServoControl() {
  // CORS headers
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");

  // Parse JSON body
  String body = server.arg("plain");

  StaticJsonDocument<200> doc;
  DeserializationError error = deserializeJson(doc, body);

  if (error) {
    server.send(400, "application/json",
                "{\"status\":\"error\",\"message\":\"Invalid JSON\"}");
    Serial.println("⚠️ Servo command: Invalid JSON");
    return;
  }

  // Extract servo and angle
  const char *servo = doc["servo"]; // "left" or "right"
  int angle = doc["angle"];         // 0-180

  // Validate
  if (!servo || angle < 0 || angle > 180) {
    server.send(
        400, "application/json",
        "{\"status\":\"error\",\"message\":\"Invalid servo or angle\"}");
    Serial.println("⚠️ Servo command: Invalid parameters");
    return;
  }

  // Build LoRA command: "SERVO,left,90"
  String loraCommand = "SERVO," + String(servo) + "," + String(angle);

  // Send via LoRA
  LoRa.beginPacket();
  LoRa.print(loraCommand);
  LoRa.endPacket();

  Serial.print("📤 Sending servo command: ");
  Serial.println(loraCommand);

  // Respond to HTTP request
  String response = "{\"status\":\"ok\",\"servo\":\"" + String(servo) +
                    "\",\"angle\":" + String(angle) + "}";
  server.send(200, "application/json", response);

  // Blink RX LED to indicate command sent
  digitalWrite(LED_RX, HIGH);
  delay(50);
  digitalWrite(LED_RX, LOW);
}

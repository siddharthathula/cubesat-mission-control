#include <ESP8266WiFi.h>
#include <espnow.h>

// Structure must match the data SENT, but here we are receiving a STRING (char
// array) ESP-NOW receives raw bytes. We just print them.

void OnDataRecv(uint8_t *mac, uint8_t *incomingData, uint8_t len) {
  // We received a packet. It's a CSV string.
  // Just print it to Serial for the Python Bridge to read.

  // Ensure null termination if treating as string, though usually not sent.
  // We print char by char or construct a String.

  for (int i = 0; i < len; i++) {
    Serial.print(",");
    Serial.println(WiFi.RSSI()); // Appending WiFi RSSI (approximate)
  }

  void setup() {
    // Initialize Serial Monitor
    Serial.begin(115200);

    // Set device as a Wi-Fi Station
    WiFi.mode(WIFI_STA);

    // Init ESP-NOW
    if (esp_now_init() != 0) {
      Serial.println("Error initializing ESP-NOW");
      return;
    }

    // Register for recv CB to get data
    esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
    esp_now_register_recv_cb(OnDataRecv);

    Serial.println("ESP8266 Low Latency Receiver Ready.");
  }

  void loop() {
    // Nothing to do here, all happens in OnDataRecv
  }

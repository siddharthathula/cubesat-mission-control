# How to Use the Custom Low-Latency Dashboard

This guide explains how to launch your new generic "Sci-Fi" dashboard for Project CubeSat.

## Features
-   **Real-time Attitude Visualization:** 3D Cube rotating based on accelerometer data.
-   **Ionic Propulsion Status:** Visual feedback for High Voltage rails.
-   **Environmental Data:** Live graphs for Lux, Pressure, Altitude.
-   **Safety Alerts:** Instant warnings for Fire/Motion.
-   **Battery Monitoring:** Detailed voltage breakdown.

## Prerequisites
-   Same setup as before (Python 3 installed).
-   ESP32 (LoRa) OR ESP8266 (ESP-NOW) connected via USB.

## Steps to Launch

1.  **Connect the Receiver:**
    -   Plug in your Ground Station ESP32 or ESP8266 to the USB port.

2.  **Run the Bridge Script:**
    Open a terminal in the `lora/hackathon/ground_station` folder:
    ```bash
    python3 receiver_bridge.py
    ```
    *You should see "Serving files from: .../custom_dashboard"*

3.  **Open the Dashboard:**
    -   Open your web browser (Chrome/Firefox).
    -   Go to: **[http://localhost:8080](http://localhost:8080)**

4.  **Enjoy:**
    -   The dashboard will automatically connect and start showing live data from the satellite!

## Troubleshooting
-   **"Searching..." forever?** Check if the Python script is running and printing "Received Packet #...".
-   **Wrong Data?** Ensure the ESP32 is flashing the correct CSV format.

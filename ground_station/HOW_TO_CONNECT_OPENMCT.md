# How to Connect NASA Open MCT to CubeSat Project

This guide explains how to visualize your LoRa telemetry using NASA's Open MCT.

## Architecture
1. **Satellite (TX)** sends data -> **Ground ESP32 (RX)** via 433MHz LoRa.
2. **Ground ESP32** sends CSV string -> **Python Script** via USB Serial.
3. **Python Script** hosts JSON API -> **Open MCT** via HTTP.

## Step 1: Set up the Python Bridge
Ensure your Ground Station receiver code is running. This creates the local API that Open MCT will talk to.
```bash
# In lora/hackathon folder
cd ground_station
python3 receiver_bridge.py
```
*Keep this terminal open.*

## Step 2: Install Open MCT
You need Node.js installed.
1. Download Open MCT (or clone it):
   ```bash
   git clone https://github.com/nasa/openmct.git
   cd openmct
   npm install
   ```

## Step 3: Add the CubeSat Plugin
We need to tell Open MCT about our specific sensors (MPU6050, BMP280, etc.).

1. Copy the `openmct_custom` files from this project into the `openmct` folder you just cloned.
   - `cubesat-plugin.js` -> `openmct/cubesat-plugin.js`
   - `index.html` -> Replace `openmct/index.html` (Or edit it to include our plugin)

## Step 4: Run Mission Control
1. In the `openmct` folder:
   ```bash
   npm start
   ```
2. Open `http://localhost:8080` in your browser.
3. You should see a "CubeSat Project" folder in the sidebar. Expansion it to see your real-time sensor data!

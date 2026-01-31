
import serial
import serial.tools.list_ports
import time
import json
import threading
import os
from http.server import HTTPServer, SimpleHTTPRequestHandler

# --- CONFIGURATION ---
SERIAL_BAUDRATE = 115200
HTTP_PORT = 8080
custom_dashboard_path = os.path.join(os.path.dirname(__file__), "../custom_dashboard")

# DATA_KEYS must match the CSV order in the Arduino code:
DATA_KEYS = [
    "packet_id", 
    "accel_x", "accel_y", "accel_z", 
    "gyro_x", "gyro_y", "gyro_z", 
    "temperature", "pressure", "altitude", 
    "mq135_air_quality", "mq7_co", 
    "color_r", "color_g", "color_b", 
    "pir_motion", "flame_detected", 
    "light_lux", 
    "voltage_solar", "voltage_bat", 
    "gps_speed", "gps_sats", "gps_lock", "rssi"
]

# Global dictionary to store the latest telemetry
latest_telemetry = {key: 0 for key in DATA_KEYS}
latest_telemetry["timestamp"] = 0

def find_esp32_port():
    ports = list(serial.tools.list_ports.comports())
    for p in ports:
        if "CP210" in p.description or "CH340" in p.description or "USB" in p.description:
            return p.device
    return None

def serial_worker():
    global latest_telemetry
    port = find_esp32_port()
    
    if not port:
        print("Waiting for ESP32/ESP8266 Receiver to be connected...")
        while not port:
            time.sleep(1)
            port = find_esp32_port()
            
    print(f"Connecting to Ground Station on {port}...")
    
    try:
        ser = serial.Serial(port, SERIAL_BAUDRATE, timeout=1)
        print("Serial Connection Established.")
        
        while True:
            if ser.in_waiting > 0:
                try:
                    line = ser.readline().decode('utf-8').strip()
                    if line and ',' in line:
                        parts = line.split(',')
                        if len(parts) >= len(DATA_KEYS):
                            timestamp = time.time() * 1000 # MS
                            
                            temp_data = {"timestamp": timestamp}
                            for i, key in enumerate(DATA_KEYS):
                                try:
                                    temp_data[key] = float(parts[i])
                                except ValueError:
                                    temp_data[key] = 0
                            
                            latest_telemetry = temp_data
                            print(f"Received Packet #{int(temp_data.get('packet_id', 0))}")
                        
                except Exception as e:
                    print(f"Serial Read Error: {e}")
            time.sleep(0.01)
            
    except Exception as e:
        print(f"Serial Connection Failed: {e}")

class TelemetryHandler(SimpleHTTPRequestHandler):
    def do_GET(self):
        if self.path == '/telemetry':
            self.send_response(200)
            self.send_header('Content-type', 'application/json')
            self.send_header('Access-Control-Allow-Origin', '*') 
            self.end_headers()
            
            json_response = json.dumps(latest_telemetry)
            self.wfile.write(json_response.encode('utf-8'))
        elif self.path == '/history':
             self.send_response(200)
             self.send_header('Content-type', 'application/json')
             self.end_headers()
             self.wfile.write(b'[]')
        else:
            # Serve files from custom_dashboard directory
            original_path = self.path
            if self.path == '/' or self.path == '':
                self.path = '/index.html'
            
            # Construct absolute path to file inside custom_dashboard
            file_path = os.path.abspath(os.path.join(custom_dashboard_path, self.path.lstrip('/')))
            
            # Check if file exists and is within the allowed directory
            if os.path.exists(file_path) and file_path.startswith(os.path.abspath(custom_dashboard_path)):
                 # Temporarily change directory to serve the file correctly via SimpleHTTPRequestHandler logic
                 # Or handle manually. SimpleHTTPRequestHandler expects to be IN the directory.
                 # Let's do manual reading for simplicity and security.
                 try:
                     with open(file_path, 'rb') as f:
                        content = f.read()
                     self.send_response(200)
                     if file_path.endswith('.html'):
                         self.send_header('Content-type', 'text/html')
                     elif file_path.endswith('.css'):
                         self.send_header('Content-type', 'text/css')
                     elif file_path.endswith('.js'):
                         self.send_header('Content-type', 'application/javascript')
                     self.end_headers()
                     self.wfile.write(content)
                 except Exception as e:
                     self.send_response(500)
                     self.end_headers()
                     print(f"Error serving file: {e}")
            else:
                self.send_response(404)
                self.end_headers()
                self.wfile.write(b'404 Not Found')

def start_server():
    server_address = ('', HTTP_PORT)
    httpd = HTTPServer(server_address, TelemetryHandler)
    print(f"Dashboard available at http://localhost:{HTTP_PORT}/")
    print(f"Serving files from: {custom_dashboard_path}")
    httpd.serve_forever()

if __name__ == "__main__":
    # Start Serial Thread
    t1 = threading.Thread(target=serial_worker)
    t1.daemon = True
    t1.start()
    
    # Start HTTP Server (Blocking)
    try:
        start_server()
    except KeyboardInterrupt:
        print("Shutting down...")

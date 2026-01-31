
/**
 * CubeSat Project - Open MCT Plugin
 * Defines the telemetry dictionary and fetch/subscription logic.
 */

function CubeSatPlugin() {
    return function install(openmct) {

        // 1. Define the hierarchical structure (Folder -> CubeSat)
        openmct.objects.addRoot({
            namespace: 'cubesat-namespace',
            key: 'cubesat-folder'
        });

        openmct.objects.addProvider('cubesat-namespace', {
            get: function (identifier) {
                return Promise.resolve({
                    identifier: identifier,
                    name: 'CubeSat Project',
                    type: 'folder',
                    location: 'ROOT'
                });
            }
        });

        // 2. Define the Telemetry Dictionary - ALL CubeSat Sensors
        var measurements = [
            // MPU6050 - Accelerometer
            { key: "accel_x", name: "Accel X", units: "m/s²", format: "float" },
            { key: "accel_y", name: "Accel Y", units: "m/s²", format: "float" },
            { key: "accel_z", name: "Accel Z", units: "m/s²", format: "float" },

            // MPU6050 - Gyroscope
            { key: "gyro_x", name: "Gyro X", units: "°/s", format: "float" },
            { key: "gyro_y", name: "Gyro Y", units: "°/s", format: "float" },
            { key: "gyro_z", name: "Gyro Z", units: "°/s", format: "float" },

            // BMP280 - Environmental
            { key: "temperature", name: "Temperature", units: "°C", format: "float" },
            { key: "pressure", name: "Pressure", units: "hPa", format: "float" },
            { key: "altitude", name: "Altitude", units: "m", format: "float" },

            // Air Quality
            { key: "mq135_air_quality", name: "Air Quality (MQ135)", units: "ppm", format: "integer" },
            { key: "mq7_co", name: "CO Level (MQ7)", units: "ppm", format: "integer" },

            // TCS34725 - RGB Color Sensor
            { key: "color_r", name: "Red Channel", units: "ADU", format: "integer" },
            { key: "color_g", name: "Green Channel", units: "ADU", format: "integer" },
            { key: "color_b", name: "Blue Channel", units: "ADU", format: "integer" },
            { key: "light_lux", name: "TCS34725 Light", units: "lux", format: "float" },

            // BH1750 - High-Precision Ambient Light
            { key: "ambient_light_lux", name: "BH1750 Ambient Light", units: "lux", format: "float" },

            // Power Management
            { key: "voltage_solar", name: "Solar Panel Voltage", units: "V", format: "float" },
            { key: "voltage_bat", name: "Battery Voltage", units: "V", format: "float" },

            // GPS Data
            { key: "gps_lat", name: "Latitude", units: "°", format: "float" },
            { key: "gps_lon", name: "Longitude", units: "°", format: "float" },
            { key: "gps_alt", name: "GPS Altitude", units: "m", format: "float" },
            { key: "gps_speed", name: "Ground Speed", units: "km/h", format: "float" },
            { key: "gps_sats", name: "Satellites Tracked", units: "", format: "integer" },
            { key: "gps_lock", name: "GPS Fix Type", units: "", format: "integer" },

            // Safety Sensors
            { key: "pir_motion", name: "Thermal Bio-Scanner", units: "", format: "integer" },
            { key: "flame_detected", name: "Flame Detection", units: "", format: "integer" },

            // Link Quality
            { key: "rssi", name: "Signal Strength (RSSI)", units: "dBm", format: "integer" },
            { key: "snr", name: "Signal-to-Noise Ratio", units: "dB", format: "float" }
        ];

        var domainObject = {
            identifier: { namespace: 'cubesat-namespace', key: 'cubesat-telemetry' },
            name: 'CubeSat Telemetry',
            type: 'cubesat-telemetry',
            telemetry: {
                values: measurements.map(m => {
                    return {
                        key: m.key,
                        name: m.name,
                        units: m.units,
                        format: m.format,
                        hints: {
                            range: 1
                        }
                    };
                }).concat([{
                    key: "timestamp",
                    name: "Timestamp",
                    format: "utc",
                    hints: {
                        domain: 1
                    }
                }])
            },
            location: 'cubesat-namespace:cubesat-folder'
        };

        // Add the telemetry object provider
        openmct.objects.addProvider('cubesat-namespace', {
            get: function (identifier) {
                if (identifier.key === 'cubesat-telemetry') {
                    return Promise.resolve(domainObject);
                }
                return Promise.reject();
            }
        });

        // 3. Define the Telemetry Provider (Fetch Logic)
        openmct.telemetry.addProvider({
            supportsRequest: function (domainObject) {
                return domainObject.type === 'cubesat-telemetry';
            },
            supportsSubscribe: function (domainObject) {
                return domainObject.type === 'cubesat-telemetry';
            },
            request: function (domainObject, options) {
                // Use ESP32 ground station IP or localhost
                var endpoint = 'http://192.168.4.1/telemetry';
                return fetch(endpoint)
                    .then(response => response.json())
                    .catch(() => []); // Return empty array if connection fails
            },
            subscribe: function (domainObject, callback) {
                var endpoint = 'http://192.168.4.1/telemetry';
                var interval = setInterval(function () {
                    fetch(endpoint)
                        .then(response => response.json())
                        .then(function (data) {
                            // Add timestamp for OpenMCT
                            data.timestamp = Date.now();
                            callback(data);
                        })
                        .catch(err => console.warn('Telemetry fetch failed:', err));
                }, 1000); // Poll every 1 second

                return function unsubscribe() {
                    clearInterval(interval);
                };
            }
        });

        openmct.types.addType('cubesat-telemetry', {
            name: 'CubeSat Telemetry Source',
            description: 'Real-time telemetry from LoRa',
            cssClass: 'icon-telemetry'
        });
    };
}

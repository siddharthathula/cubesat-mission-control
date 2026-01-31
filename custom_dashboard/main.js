// ========================================
// PROFESSIONAL CUBESAT DASHBOARD JS
// ========================================

const API_URL = 'http://10.112.78.40/telemetry';
const REFRESH_RATE = 200; // Updated to 200ms for faster live databal State
// Global State
let currentView = 'overview';
let isConnected = false;
let historyData = [];
let lastUpdate = Date.now();
let startTime = Date.now();
let missionSeconds = 0;
let packetCount = 0;
let world = null;

// Charts
let timeSeriesChart = null;
let spectralChart = null;
let accelChart = null;
let gyroChart = null;
let redChart = null;
let greenChart = null;
let blueChart = null;
let envChart = null;
let mq135Chart = null;
let mq7Chart = null;
let pirChart = null;

// ========================================
// INITIALIZATION
// ========================================

document.addEventListener('DOMContentLoaded', () => {
    initNavigation();
    initCharts();
    initGlobe();
    startDataFetch();
    startSessionTimer();
});

// ========================================
// NAVIGATION
// ========================================

function initNavigation() {
    const navItems = document.querySelectorAll('.nav-item');

    navItems.forEach(item => {
        item.addEventListener('click', (e) => {
            e.preventDefault();
            const view = item.dataset.view;
            switchView(view);

            // Update active state
            navItems.forEach(nav => nav.classList.remove('active'));
            item.classList.add('active');
        });
    });

    // Sidebar toggle for mobile
    const sidebarToggle = document.getElementById('sidebarToggle');
    const sidebar = document.getElementById('sidebar');

    if (sidebarToggle) {
        sidebarToggle.addEventListener('click', () => {
            sidebar.classList.toggle('open');
        });
    }
}

function switchView(viewName) {
    // Hide all views
    document.querySelectorAll('.view').forEach(view => {
        view.classList.remove('active');
    });

    // Show selected view
    const targetView = document.getElementById(`view-${viewName}`);
    if (targetView) {
        targetView.classList.add('active');
        currentView = viewName;

        // Resize globe if switching to globe view
        if (viewName === 'globe' && world) {
            setTimeout(() => world.controls().autoRotate = true, 100);
        }
    }
}

// ========================================
// CHARTS INITIALIZATION
// ========================================

function initCharts() {
    // Common Options
    const commonOptions = {
        responsive: true,
        maintainAspectRatio: false,
        animation: false,
        interaction: { mode: 'index', intersect: false },
        scales: {
            x: { ticks: { color: '#9ba3af' }, grid: { color: '#2f3542' } },
            y: { ticks: { color: '#9ba3af' }, grid: { color: '#2f3542' } }
        },
        plugins: { legend: { labels: { color: '#e6e8eb' } } }
    };

    // 1. Time Series (Overview)
    const timeSeriesCtx = document.getElementById('timeSeriesChart');
    if (timeSeriesCtx) {
        timeSeriesChart = new Chart(timeSeriesCtx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [
                    { label: 'Altitude (m)', data: [], borderColor: '#4a90e2', tension: 0.4, yAxisID: 'y' },
                    { label: 'Temperature (°C)', data: [], borderColor: '#ff9800', tension: 0.4, yAxisID: 'y1' }
                ]
            },
            options: {
                ...commonOptions,
                scales: {
                    ...commonOptions.scales,
                    y1: { position: 'right', grid: { display: false }, ticks: { color: '#ff9800' } }
                }
            }
        });
    }

    // 2. Spectral Bar (Overview)
    const spectralCtx = document.getElementById('spectralChart');
    if (spectralCtx) {
        spectralChart = new Chart(spectralCtx, {
            type: 'bar',
            data: {
                labels: ['Red', 'Green', 'Blue'],
                datasets: [{
                    label: 'Intensity',
                    data: [0, 0, 0],
                    backgroundColor: ['rgba(244, 67, 54, 0.6)', 'rgba(76, 175, 80, 0.6)', 'rgba(74, 144, 226, 0.6)']
                }]
            },
            options: { ...commonOptions, plugins: { legend: { display: false } } }
        });
    }

    // 3. Accelerometer
    const accelCtx = document.getElementById('accelChart');
    if (accelCtx) {
        accelChart = new Chart(accelCtx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [
                    { label: 'X', data: [], borderColor: '#f44336', borderWidth: 1, pointRadius: 0 },
                    { label: 'Y', data: [], borderColor: '#4caf50', borderWidth: 1, pointRadius: 0 },
                    { label: 'Z', data: [], borderColor: '#4a90e2', borderWidth: 1, pointRadius: 0 }
                ]
            },
            options: commonOptions
        });
    }

    // 4. Gyroscope
    const gyroCtx = document.getElementById('gyroChart');
    if (gyroCtx) {
        gyroChart = new Chart(gyroCtx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [
                    { label: 'X', data: [], borderColor: '#f44336', borderWidth: 1, pointRadius: 0 },
                    { label: 'Y', data: [], borderColor: '#4caf50', borderWidth: 1, pointRadius: 0 },
                    { label: 'Z', data: [], borderColor: '#4a90e2', borderWidth: 1, pointRadius: 0 }
                ]
            },
            options: commonOptions
        });
    }

    // 5. RGB Histories
    ['red', 'green', 'blue'].forEach(color => {
        const ctx = document.getElementById(`${color}Chart`);
        if (ctx) {
            const chart = new Chart(ctx, {
                type: 'line',
                data: {
                    labels: [],
                    datasets: [{
                        label: `${color.toUpperCase()} Intensity`,
                        data: [],
                        borderColor: color === 'red' ? '#f44336' : (color === 'green' ? '#4caf50' : '#4a90e2'),
                        fill: true,
                        backgroundColor: color === 'red' ? 'rgba(244, 67, 54, 0.1)' : (color === 'green' ? 'rgba(76, 175, 80, 0.1)' : 'rgba(74, 144, 226, 0.1)')
                    }]
                },
                options: commonOptions
            });
            if (color === 'red') redChart = chart;
            if (color === 'green') greenChart = chart;
            if (color === 'blue') blueChart = chart;
        }
    });

    // 6. Environmental (Temp/Pressure)
    const envCtx = document.getElementById('envChart');
    if (envCtx) {
        envChart = new Chart(envCtx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [
                    { label: 'Temp (°C)', data: [], borderColor: '#ff9800', yAxisID: 'y' },
                    { label: 'Pressure (hPa)', data: [], borderColor: '#9c27b0', yAxisID: 'y1' }
                ]
            },
            options: {
                ...commonOptions,
                scales: {
                    ...commonOptions.scales,
                    y1: { position: 'right', grid: { display: false } }
                }
            }
        });
    }

    // 7. MQ135 Air Quality
    const mq135Ctx = document.getElementById('mq135Chart');
    if (mq135Ctx) {
        mq135Chart = new Chart(mq135Ctx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [{
                    label: 'Air Quality (PPM)',
                    data: [],
                    borderColor: '#9b59b6',
                    borderWidth: 2,
                    fill: false,
                    tension: 0.4
                }]
            },
            options: commonOptions
        });
    }

    // 8. MQ7 CO
    const mq7Ctx = document.getElementById('mq7Chart');
    if (mq7Ctx) {
        mq7Chart = new Chart(mq7Ctx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [{
                    label: 'CO Level (PPM)',
                    data: [],
                    borderColor: '#e74c3c',
                    borderWidth: 2,
                    fill: false,
                    tension: 0.4
                }]
            },
            options: commonOptions
        });
    }

    // 9. Bio-Scan (PIR)
    const pirCtx = document.getElementById('pirChart');
    if (pirCtx) {
        pirChart = new Chart(pirCtx, {
            type: 'line',
            data: {
                labels: [],
                datasets: [{
                    label: 'Motion Detected (0/1)',
                    data: [],
                    borderColor: '#e67e22',
                    backgroundColor: 'rgba(230, 126, 34, 0.2)',
                    borderWidth: 2,
                    fill: true,
                    stepped: true
                }]
            },
            options: {
                ...commonOptions,
                scales: {
                    y: { min: 0, max: 1.5, ticks: { stepSize: 1 } },
                    x: { display: false }
                }
            }
        });
    }
}

// ========================================
// GLOBE INITIALIZATION
// ========================================

function initGlobe() {
    const globeContainer = document.getElementById('globeViz');
    if (!globeContainer) return;

    try {
        world = Globe()
            (globeContainer)
            .globeImageUrl('https://unpkg.com/three-globe/example/img/earth-night.jpg')
            .bumpImageUrl('https://unpkg.com/three-globe/example/img/earth-topology.png')
            .backgroundImageUrl('https://unpkg.com/three-globe/example/img/night-sky.png')
            .pointAltitude('alt')
            .pointColor(() => '#ff4444') // Bright red for satellite marker
            .pointRadius(1.0) // Larger point for visibility
            .pointsMerge(true);

        // MAXED OUT: Super responsive controls per user request
        const controls = world.controls();
        controls.autoRotate = false;
        controls.enableDamping = true;
        controls.dampingFactor = 0.1; // Quick stop
        controls.rotateSpeed = 2.5; // VERY FAST (3x default)
        controls.zoomSpeed = 1.5;
        controls.minDistance = 120;
        controls.maxDistance = 600;

        // Add grab cursor for visual feedback
        globeContainer.style.cursor = 'grab';
        globeContainer.addEventListener('mousedown', () => globeContainer.style.cursor = 'grabbing');
        globeContainer.addEventListener('mouseup', () => globeContainer.style.cursor = 'grab');

        world.pointOfView({ lat: 20, lng: 0, altitude: 2.5 });

        console.log('Globe.gl initialized with FAST controls (2.5x)');
    } catch (error) {
        console.error('Globe initialization failed:', error);
    }
}

// ========================================
// DATA FETCHING
// ========================================

function startDataFetch() {
    setInterval(fetchTelemetry, REFRESH_RATE);
}

async function fetchTelemetry() {
    try {
        const res = await fetch(API_URL);
        const data = await res.json();

        if (data) {
            if (!isConnected) {
                isConnected = true;
                updateConnectionStatus(true);
            }
            updateDashboard(data);
            window.latestTelemetry = data; // Global for debugging
            packetCount++;
        }
    } catch (error) {
        if (isConnected) {
            isConnected = false;
            updateConnectionStatus(false);
        }
    }
}

function updateConnectionStatus(connected) {
    const statusIndicator = document.getElementById('statusIndicator');
    const linkStatus = document.getElementById('linkStatus');

    if (statusIndicator) {
        if (connected) {
            statusIndicator.classList.add('connected');
            linkStatus.textContent = 'Connected';
        } else {
            statusIndicator.classList.remove('connected');
            linkStatus.textContent = 'Searching...';
        }
    }
}

// ========================================
// DASHBOARD UPDATE
// ========================================

function updateDashboard(data) {
    historyData.push(data);
    if (historyData.length > 5000) historyData.shift();

    // Update header
    updateHeader(data);

    // Update status cards
    updateStatusCards(data);

    // Update attitude
    updateAttitude(data);

    // Update environmental sensors
    updateEnvironmentalSensors(data);

    // Update charts
    updateCharts(data);

    // Update globe
    updateGlobe(data);

    // Update GPS/Navigation page
    updateGPSNav(data);

    // Update telemetry table
    updateTelemetryTable(data);

    // Update diagnostics
    updateDiagnostics(data);

    // Log events
    logEvent(data);

    // Update Mission Duration
    updateMissionTimer();

    // Update Signal Metrics
    updateSignalMetrics(data);
}

function updateMissionTimer() {
    missionSeconds = Math.floor((Date.now() - startTime) / 1000);
    const h = Math.floor(missionSeconds / 3600).toString().padStart(2, '0');
    const m = Math.floor((missionSeconds % 3600) / 60).toString().padStart(2, '0');
    const s = (missionSeconds % 60).toString().padStart(2, '0');

    const missionTimerEl = document.getElementById('missionDuration');
    if (missionTimerEl) {
        missionTimerEl.textContent = `${h}:${m}:${s}`;
    }
}

function updateSignalMetrics(data) {
    const snrEl = document.getElementById('snrValue');
    if (snrEl && data.rssi) {
        const rssi = parseInt(data.rssi);
        const snr = rssi + 120; // Fake SNR calculation
        snrEl.textContent = `${snr} dB`;

        const bars = document.querySelectorAll('#signalBars .bar');
        const activeCount = Math.max(1, Math.min(4, Math.floor((rssi + 110) / 15)));

        bars.forEach((bar, i) => {
            if (i < activeCount) bar.classList.add('active');
            else bar.classList.remove('active');
        });
    }
}

function updateHeader(data) {
    // GPS Status
    const gpsStatus = document.getElementById('gpsStatus');
    if (gpsStatus) {
        const hasLock = data.gps_lock > 0;
        gpsStatus.textContent = hasLock ? 'LOCKED' : 'NO LOCK';
        gpsStatus.style.color = hasLock ? '#4caf50' : '#6b7280';
    }

    // Packet Count
    const packetCountEl = document.getElementById('packetCount');
    if (packetCountEl) {
        packetCountEl.textContent = packetCount;
    }

    // RSSI
    const rssiValue = document.getElementById('rssiValue');
    if (rssiValue && data.rssi) {
        rssiValue.textContent = `${data.rssi} dBm`;
        const rssi = parseInt(data.rssi);
        rssiValue.style.color = rssi > -70 ? '#4caf50' : (rssi > -90 ? '#ff9800' : '#f44336');
    }
}

function updateStatusCards(data) {
    // System Health (simple calculation based on sensor status)
    const health = Math.min(100, 80 + (data.gps_lock > 0 ? 10 : 0) + (data.rssi > -80 ? 10 : 0));
    const healthEl = document.getElementById('systemHealth');
    if (healthEl) healthEl.textContent = `${health}%`;

    // Position Summary
    const posEl = document.getElementById('positionSummary');
    if (posEl && data.gps_lat && data.gps_lon) {
        posEl.textContent = `${data.gps_lat.toFixed(2)}°, ${data.gps_lon.toFixed(2)}°`;
    }

    // Power Status
    const powerEl = document.getElementById('powerStatus');
    if (powerEl && data.voltage_bat) {
        const voltage = parseFloat(data.voltage_bat);
        powerEl.textContent = `${voltage.toFixed(2)}V`;
    }

    // Solar Power (NEW!)
    const solarEl = document.getElementById('solarPower');
    if (solarEl && data.voltage_solar) {
        const voltage = parseFloat(data.voltage_solar);
        solarEl.textContent = `${voltage.toFixed(2)}V`;
    }

    // Battery Voltage (NEW!)
    const batteryEl = document.getElementById('batteryVoltage');
    if (batteryEl && data.voltage_bat) {
        const voltage = parseFloat(data.voltage_bat);
        batteryEl.textContent = `${voltage.toFixed(2)}V`;
    }

    // Ambient Light BH1750 (NEW!)
    const ambientEl = document.getElementById('ambientLight');
    if (ambientEl && data.ambient_light_lux !== undefined) {
        const lux = parseFloat(data.ambient_light_lux);
        ambientEl.textContent = `${lux.toFixed(1)} lux`;
    }

    // Link Quality
    const linkEl = document.getElementById('linkQuality');
    if (linkEl && data.rssi) {
        const rssi = parseInt(data.rssi);
        const quality = Math.max(0, Math.min(100, (rssi + 100) * 2));
        linkEl.textContent = `${quality}%`;
    }
}

function updateAttitude(data) {
    const cube = document.getElementById('attitudeCube');
    const pitchEl = document.getElementById('pitchValue');
    const rollEl = document.getElementById('rollValue');
    const yawEl = document.getElementById('yawValue');

    if (cube && data.accel_x !== undefined) {
        const ax = data.accel_x || 0;
        const ay = data.accel_y || 0;
        const az = data.accel_z || 0;

        const roll = Math.atan2(ay, az) * 180 / Math.PI;
        const pitch = Math.atan2(-ax, Math.sqrt(ay * ay + az * az)) * 180 / Math.PI;
        const yaw = (data.gyro_z || 0) / 10;

        cube.style.transform = `rotateX(${-pitch}deg) rotateY(${yaw}deg) rotateZ(${-roll}deg)`;

        if (pitchEl) pitchEl.textContent = `${pitch.toFixed(1)}°`;
        if (rollEl) rollEl.textContent = `${roll.toFixed(1)}°`;
        if (yawEl) yawEl.textContent = `${yaw.toFixed(1)}°`;
    }
}

function updateEnvironmentalSensors(data) {
    // Temperature
    updateGauge('temp', data.temperature || 0, -20, 60);

    // Pressure
    updateGauge('press', data.pressure || 0, 900, 1100);

    // Altitude
    updateGauge('alt', data.altitude || 0, 0, 2000);

    // Light
    updateGauge('lux', data.light_lux || 0, 0, 50000);

    // Gas Sensors (NEW!)
    updateGauge('mq135', data.mq135_air_quality || 0, 0, 1024);
    updateGauge('mq7', data.mq7_co || 0, 0, 1024);
}

function updateGauge(id, value, min, max) {
    const gaugeValue = document.getElementById(`${id}Value`);
    const gaugeFill = document.getElementById(`${id}GaugeFill`);

    if (gaugeValue) {
        gaugeValue.textContent = typeof value === 'number' ? value.toFixed(1) : '--';
    }

    if (gaugeFill) {
        const percentage = Math.max(0, Math.min(100, ((value - min) / (max - min)) * 100));
        const circumference = 283;
        const offset = circumference - (percentage / 100 * circumference);
        gaugeFill.style.strokeDashoffset = offset;
    }
}

function updateCharts(data) {
    const now = new Date().toLocaleTimeString();

    // Helper to push data and shift if too long
    const updateLineChart = (chart, values) => {
        if (!chart) return;
        if (chart.data.labels.length > 50) {
            chart.data.labels.shift();
            chart.data.datasets.forEach(ds => ds.data.shift());
        }
        chart.data.labels.push(now);
        chart.data.datasets.forEach((ds, i) => ds.data.push(values[i]));
        chart.update();
    };

    // 1. Time Series
    if (timeSeriesChart) {
        updateLineChart(timeSeriesChart, [data.altitude || 0, data.temperature || 0]);
    }

    // 2. Spectral Bar
    if (spectralChart) {
        spectralChart.data.datasets[0].data = [data.color_r || 0, data.color_g || 0, data.color_b || 0];
        spectralChart.update();
    }

    // 3. Accel & Gyro
    updateLineChart(accelChart, [data.accel_x || 0, data.accel_y || 0, data.accel_z || 0]);
    updateLineChart(gyroChart, [data.gyro_x || 0, data.gyro_y || 0, data.gyro_z || 0]);

    // 4. RGB
    updateLineChart(redChart, [data.color_r || 0]);
    updateLineChart(greenChart, [data.color_g || 0]);
    updateLineChart(blueChart, [data.color_b || 0]);

    // 5. Env
    updateLineChart(envChart, [data.temperature || 0, data.pressure || 0]);

    // 6. Gas & Bio (NEW!)
    updateLineChart(mq135Chart, [data.mq135_air_quality || 0]);
    updateLineChart(mq7Chart, [data.mq7_co || 0]);
    updateLineChart(pirChart, [data.pir_motion || 0]);
}

function updateGlobe(data) {
    if (!world) return;

    const lat = data.gps_lat || 0;
    const lon = data.gps_lon || 0;
    const gpsAlt = data.gps_alt || 0; // meters above sea level
    const hasLock = data.gps_lock > 0;
    const satCount = data.gps_sats || 0;

    // Update sidebar metrics
    document.getElementById('latValue').textContent = `${lat.toFixed(5)}°`;
    document.getElementById('lonValue').textContent = `${lon.toFixed(5)}°`;
    document.getElementById('gpsAltValue').textContent = `${gpsAlt.toFixed(1)} m`;
    document.getElementById('speedValue').textContent = `${(data.gps_speed || 0).toFixed(1)} km/h`;
    document.getElementById('satsValue').textContent = satCount;

    // IMPROVED: Show satellite count on main header too
    const headerSatCount = document.getElementById('gpsStatus');
    if (headerSatCount && satCount > 0) {
        headerSatCount.textContent = `${satCount} SATS`;
        headerSatCount.style.color = satCount >= 4 ? '#4caf50' : '#ff9800';
    }

    if (hasLock && (lat !== 0 || lon !== 0)) {
        // IMPROVED: Realistic altitude visualization
        // Scale altitude to show height above Earth in 3D space
        // 0m = surface (0.01), 500m = 0.015, 10km = 0.03, 100km = 0.5 (Kármán line), 400km = 1.0 (ISS orbit)
        let visualAlt = 0.01; // Default at surface

        if (gpsAlt > 0) {
            if (gpsAlt < 1000) {
                // 0-1km: Small increments (0.01 - 0.02)
                visualAlt = 0.01 + (gpsAlt / 1000) * 0.01;
            } else if (gpsAlt < 10000) {
                // 1-10km: Aircraft altitude (0.02 - 0.1)
                visualAlt = 0.02 + ((gpsAlt - 1000) / 9000) * 0.08;
            } else if (gpsAlt < 100000) {
                // 10-100km: High altitude (0.1 - 0.5) approaching space
                visualAlt = 0.1 + ((gpsAlt - 10000) / 90000) * 0.4;
            } else {
                // 100km+: Space! (0.5 - 1.0) up to ISS orbit
                visualAlt = 0.5 + Math.min((gpsAlt - 100000) / 300000, 0.5);
            }
        }

        // Color-code based on altitude
        let pointColor = '#4a90e2'; // Blue (default)
        if (gpsAlt > 100000) pointColor = '#ff4444'; // Red (space!)
        else if (gpsAlt > 10000) pointColor = '#ff9800'; // Orange (high altitude)
        else if (gpsAlt > 1000) pointColor = '#4caf50'; // Green (aircraft)

        world.pointsData([{
            lat: lat,
            lng: lon,
            alt: visualAlt,
            color: pointColor
        }]);

        if (currentView === 'globe') {
            const currentPov = world.pointOfView();
            world.pointOfView({ lat: lat, lng: lon, altitude: currentPov.altitude }, 1000);
        }
    } else {
        world.pointsData([]);
    }
}

// Update GPS/Navigation page (separate from Globe page)
function updateGPSNav(data) {
    // Position Data elements
    const gpsLat = document.getElementById('gpsLatitude');
    const gpsLon = document.getElementById('gpsLongitude');
    const gpsAlt = document.getElementById('gpsAltitudeMSL');
    const gpsSpeed = document.getElementById('gpsGroundSpeed');
    const gpsSats = document.getElementById('gpsSatsTracked');
    const gpsFixType = document.getElementById('gpsFixType');

    if (gpsLat) gpsLat.textContent = `${(data.gps_lat || 0).toFixed(6)}°`;
    if (gpsLon) gpsLon.textContent = `${(data.gps_lon || 0).toFixed(6)}°`;
    if (gpsAlt) gpsAlt.textContent = `${(data.gps_alt || 0).toFixed(1)} m`;
    if (gpsSpeed) gpsSpeed.textContent = `${(data.gps_speed || 0).toFixed(1)} km/h`;
    if (gpsSats) gpsSats.textContent = data.gps_sats || 0;

    // Fix Type
    if (gpsFixType) {
        const fixType = data.gps_lock || 0;
        if (fixType === 0) {
            gpsFixType.textContent = 'NO FIX';
            gpsFixType.style.color = '#f44336';
        } else if (fixType === 1) {
            gpsFixType.textContent = '2D FIX';
            gpsFixType.style.color = '#ff9800';
        } else {
            gpsFixType.textContent = '3D FIX';
            gpsFixType.style.color = '#4caf50';
        }
    }
}


function updateTelemetryTable(data) {
    const tbody = document.getElementById('telemetryTableBody');
    if (!tbody) return;

    const parameters = [
        { name: 'Acceleration X', value: data.accel_x, unit: 'm/s²' },
        { name: 'Acceleration Y', value: data.accel_y, unit: 'm/s²' },
        { name: 'Acceleration Z', value: data.accel_z, unit: 'm/s²' },
        { name: 'Gyro X', value: data.gyro_x, unit: '°/s' },
        { name: 'Gyro Y', value: data.gyro_y, unit: '°/s' },
        { name: 'Gyro Z', value: data.gyro_z, unit: '°/s' },
        { name: 'Temperature', value: data.temperature, unit: '°C' },
        { name: 'Pressure', value: data.pressure, unit: 'hPa' },
        { name: 'Altitude', value: data.altitude, unit: 'm' },
        { name: 'Light', value: data.light_lux, unit: 'lux' },
        { name: 'GPS Latitude', value: data.gps_lat, unit: '°' },
        { name: 'GPS Longitude', value: data.gps_lon, unit: '°' },
        { name: 'GPS Altitude', value: data.gps_alt, unit: 'm' },
        { name: 'GPS Speed', value: data.gps_speed, unit: 'km/h' },
        { name: 'Air Quality (MQ135)', value: data.mq135_air_quality, unit: 'PPM' },
        { name: 'Carbon Monoxide (MQ7)', value: data.mq7_co, unit: 'PPM' },
        { name: 'Bio-Scan Motion', value: data.pir_motion, unit: '0/1' },
        { name: 'RSSI', value: data.rssi, unit: 'dBm' }
    ];

    tbody.innerHTML = parameters.map(p => `
        <tr>
            <td>${p.name}</td>
            <td style="font-family: 'Roboto Mono'; color: #e6e8eb;">${p.value !== undefined ? p.value.toFixed(2) : '--'}</td>
            <td style="color: #9ba3af;">${p.unit}</td>
            <td><span style="color: #4caf50; font-size: 11px;">●</span> NORMAL</td>
        </tr>
    `).join('');
}

function updateDiagnostics(data) {
    // Thruster status (placeholder - would need actual control commands)
    // PIR Alert
    const pirAlert = document.getElementById('pirAlert');
    if (pirAlert && data.pir_motion !== undefined) {
        if (data.pir_motion > 0) {
            pirAlert.classList.add('active');
            pirAlert.querySelector('.alert-status').textContent = 'MOTION DETECTED';
        } else {
            pirAlert.classList.remove('active');
            pirAlert.querySelector('.alert-status').textContent = 'NO MOTION';
        }
    }

    // Flame Alert
    const flameAlert = document.getElementById('flameAlert');
    if (flameAlert && data.flame_detected !== undefined) {
        if (data.flame_detected > 0) { // Active HIGH Alarm
            flameAlert.classList.add('active');
            flameAlert.querySelector('.alert-status').textContent = 'FIRE DETECTED!';
        } else {
            flameAlert.classList.remove('active');
            flameAlert.querySelector('.alert-status').textContent = 'NO FIRE';
        }
    }
}

function logEvent(data) {
    const eventsLog = document.getElementById('eventsLog');
    if (!eventsLog) return;

    const now = new Date().toLocaleTimeString();

    // Check for notable events
    if (data.gps_lock > 0 && historyData.length > 1 && historyData[historyData.length - 2].gps_lock === 0) {
        addEvent(now, 'GPS lock acquired');
    }

    if (data.pir_motion > 0) {
        addEvent(now, 'Motion detected');
    }

    if (!data.flame_detected) {
        addEvent(now, 'ALERT: Fire detected!');
    }
}

function addEvent(time, text) {
    const eventsLog = document.getElementById('eventsLog');
    const eventItem = document.createElement('div');
    eventItem.className = 'event-item';
    eventItem.innerHTML = `
        <span class="event-time">${time}</span>
        <span class="event-text">${text}</span>
    `;
    eventsLog.insertBefore(eventItem, eventsLog.firstChild);

    // Keep only last 10 events
    while (eventsLog.children.length > 10) {
        eventsLog.removeChild(eventsLog.lastChild);
    }
}

// ========================================
// SESSION TIMER
// ========================================

function startSessionTimer() {
    setInterval(() => {
        const elapsed = Date.now() - sessionStartTime;
        const hours = Math.floor(elapsed / 3600000);
        const minutes = Math.floor((elapsed % 3600000) / 60000);
        const seconds = Math.floor((elapsed % 60000) / 1000);

        const sessionTime = document.getElementById('sessionTime');
        if (sessionTime) {
            sessionTime.textContent = `Session: ${String(hours).padStart(2, '0')}:${String(minutes).padStart(2, '0')}:${String(seconds).padStart(2, '0')}`;
        }

        const exportDuration = document.getElementById('exportDuration');
        if (exportDuration) {
            exportDuration.textContent = `${String(hours).padStart(2, '0')}:${String(minutes).padStart(2, '0')}:${String(seconds).padStart(2, '0')}`;
        }

        const exportPackets = document.getElementById('exportPackets');
        if (exportPackets) {
            exportPackets.textContent = packetCount;
        }
    }, 1000);
}

// ========================================
// DATA EXPORT
// ========================================

function exportData() {
    if (historyData.length === 0) {
        alert('No data to export!');
        return;
    }

    const headers = Object.keys(historyData[0]).join(',');
    const rows = historyData.map(row => Object.values(row).join(','));
    const csvContent = 'data:text/csv;charset=utf-8,' + headers + '\n' + rows.join('\n');

    const encodedUri = encodeURI(csvContent);
    const link = document.createElement('a');
    link.setAttribute('href', encodedUri);
    link.setAttribute('download', `cubesat_telemetry_${new Date().toISOString().slice(0, 10)}.csv`);
    document.body.appendChild(link);
    link.click();
    document.body.removeChild(link);
}

function exportTelemetry() {
    exportData();
}

// Make export functions globally accessible
window.exportData = exportData;
window.exportTelemetry = exportTelemetry;

// ========================================
// SERVO CONTROL
// ========================================

// Debounce timers for servo control
let servoTimers = {};

function updateServo(servo, angle) {
    // Update UI immediately for responsiveness
    const valueElement = document.getElementById(`servo${servo.charAt(0).toUpperCase() + servo.slice(1)}Value`);
    const indicatorElement = document.getElementById(`servo${servo.charAt(0).toUpperCase() + servo.slice(1)}Indicator`);

    if (valueElement) {
        valueElement.textContent = angle + '°';
    }

    if (indicatorElement) {
        const rotation = (angle - 90) * 2; // Visual rotation
        indicatorElement.style.transform = `rotate(${rotation}deg)`;
    }

    // Debounce network request (30ms = ~33 updates/sec, fast enough for real-time)
    if (servoTimers[servo]) clearTimeout(servoTimers[servo]);

    servoTimers[servo] = setTimeout(() => {
        const command = {
            servo: servo.toLowerCase(), // FIXED: firmware expects lowercase "left" or "right"
            angle: parseInt(angle)
        };

        console.log('📤 Sending servo command:', command);
        sendCommand(command);
    }, 30); // REDUCED: 30ms for real-time control (was 200ms)
}

// ========================================
// PROPULSION CONTROL (HV & THRUSTERS)
// ========================================

function sendCommand(commandData) {
    // Send servo command to ground station -> forwards to satellite via LoRA
    fetch('http://10.112.78.40/servo', {
        method: 'POST',
        headers: {
            'Content-Type': 'application/json',
        },
        body: JSON.stringify(commandData)
    })
        .then(response => response.json())
        .then(data => {
            console.log('✓ Servo command sent:', data);
        })
        .catch(err => {
            console.error('❌ Servo command failed:', err);
        });
}

// HV Generator
function toggleHV(checked) {
    document.getElementById('hvStatus').textContent = checked ? 'ACTIVE' : 'OFF';
    document.getElementById('hvStatus').style.color = checked ? '#e74c3c' : '#bdc3c7';

    // Send Command
    // Format depends on what Ground Station expects. 
    // Assuming GS forwards raw JSON or specific format.
    // I'll send a structured object.
    const command = {
        type: 'HV',
        state: checked ? 'ON' : 'OFF'
    };
    sendPropulsionCommand(command);
}

function updateHVVoltage(value) {
    document.getElementById('hvValue').textContent = value + ' kV';

    // Throttle updates
    if (window.hvTimer) clearTimeout(window.hvTimer);
    window.hvTimer = setTimeout(() => {
        const command = {
            type: 'HV_VOLT',
            voltage: parseInt(value)
        };
        sendPropulsionCommand(command);
    }, 200);
}

// Ionic Thrusters
function toggleThruster(engine, checked) {
    const statusId = engine === 'left' ? 'bfsStatus' : 'tfsStatus';
    document.getElementById(statusId).textContent = checked ? 'ACTIVE' : 'STANDBY';
    document.getElementById(statusId).style.color = checked ? '#3498db' : '#bdc3c7';

    const command = {
        type: 'THRUSTER',
        engine: engine.toUpperCase(),
        state: checked ? 'ON' : 'OFF'
    };
    sendPropulsionCommand(command);
}

function updateThruster(engine, value) {
    const valueId = engine === 'left' ? 'bfsValue' : 'tfsValue';
    document.getElementById(valueId).textContent = value + '%';

    if (window[`thruster${engine}Timer`]) clearTimeout(window[`thruster${engine}Timer`]);
    window[`thruster${engine}Timer`] = setTimeout(() => {
        const command = {
            type: 'THRUSTER_POWER',
            engine: engine.toUpperCase(),
            power: parseInt(value)
        };
        sendPropulsionCommand(command);
    }, 200);
}

function sendPropulsionCommand(data) {
    // Sending to same endpoint for now, assuming GS handles it
    fetch('http://10.112.78.40/servo', {
        method: 'POST',
        mode: 'no-cors',
        headers: { 'Content-Type': 'text/plain' },
        body: JSON.stringify(data)
    }).catch(e => console.log('Propulsion Cmd Error', e));
}

// Make global
window.updateServo = updateServo;
window.toggleHV = toggleHV;
window.updateHVVoltage = updateHVVoltage;
window.toggleThruster = toggleThruster;
window.updateThruster = updateThruster;

function retryCamera() {
    const cam = document.getElementById('camStream');
    if (cam) {
        const baseUrl = 'http://10.112.78.75/stream'; // FIXED: Removed :81 port
        cam.src = baseUrl + '?t=' + new Date().getTime();
        console.log('Retrying camera stream...');
    }
}
window.retryCamera = retryCamera;

// Make servo control globally accessible
window.updateServo = updateServo;

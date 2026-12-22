
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <math.h>

// ---------------- Wi-Fi Access Point ----------------
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// ---------------- I2C Pins ----------------
#define SDA_PIN 21
#define SCL_PIN 22

// ---------------- BME280 ----------------
Adafruit_BME280 bme;
bool sensorFound = false;
uint8_t sensorAddress = 0;

// Reference sea-level pressure in hPa.
// Adjust this value using a reliable local pressure reference
// if you want a more meaningful altitude estimate.
const float SEA_LEVEL_PRESSURE_HPA = 1013.25;

// ---------------- Web Server ----------------
WebServer server(80);

// ---------------- Dashboard ----------------
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Rajan Robotics Weather Station</title>

<style>
body {
  margin:0;
  padding:16px;
  background:#101820;
  color:white;
  font-family:Arial,sans-serif;
  text-align:center;
}
.container {
  max-width:500px;
  margin:auto;
}
.header {
  background:#1e2b38;
  padding:18px;
  border-radius:15px;
}
h2 { color:#ff4545; }
.subtitle { color:#b8c8d8; }

.grid {
  display:grid;
  grid-template-columns:1fr 1fr;
  gap:12px;
  margin-top:16px;
}
.card {
  background:#263c50;
  padding:18px 8px;
  border-radius:12px;
}
.card h3 {
  font-size:15px;
  color:#c8d9e8;
}
.value {
  font-size:27px;
  font-weight:bold;
  color:#42d9ff;
  margin:12px 0;
}
.unit {
  font-size:13px;
  color:#b8c8d8;
}
.status {
  color:#39df83;
  margin-top:18px;
}
.footer {
  color:#aaa;
  font-size:13px;
  margin-top:20px;
}
@media(max-width:350px) {
  .grid { grid-template-columns:1fr; }
}
</style>
</head>

<body>
<div class="container">

<div class="header">
  <h2>RAJAN ROBOTICS</h2>
  <h3>Wi-Fi Smart Weather Station</h3>
  <p class="subtitle">ESP32 + BME280</p>
</div>

<div class="grid">

  <div class="card">
    <h3>Temperature</h3>
    <div class="value" id="temperature">--</div>
    <div class="unit">°C</div>
  </div>

  <div class="card">
    <h3>Humidity</h3>
    <div class="value" id="humidity">--</div>
    <div class="unit">%</div>
  </div>

  <div class="card">
    <h3>Atmospheric Pressure</h3>
    <div class="value" id="pressure">--</div>
    <div class="unit">hPa</div>
  </div>

  <div class="card">
    <h3>Estimated Altitude</h3>
    <div class="value" id="altitude">--</div>
    <div class="unit">metres</div>
  </div>

</div>

<p class="status" id="status">Connecting to sensor...</p>
<p class="unit">Automatic refresh every 2 seconds</p>

<div class="footer">
  Vision to Reality<br>
  Rajan Robotics
</div>

</div>

<script>
async function updateWeather() {
  try {
    const response = await fetch('/data');

    if (!response.ok) {
      throw new Error('Sensor data unavailable');
    }

    const data = await response.json();

    document.getElementById('temperature').innerText =
      data.temperature.toFixed(2);

    document.getElementById('humidity').innerText =
      data.humidity.toFixed(2);

    document.getElementById('pressure').innerText =
      data.pressure.toFixed(2);

    document.getElementById('altitude').innerText =
      data.altitude.toFixed(1);

    document.getElementById('status').innerText =
      'Sensor connected | Live readings';

  } catch(error) {
    document.getElementById('status').innerText =
      'Connection or sensor error';
  }
}

updateWeather();
setInterval(updateWeather, 2000);
</script>

</body>
</html>
)rawliteral";

// ---------------- Read Sensor Data ----------------
void handleData() {

  if (!sensorFound) {
    server.send(
      503,
      "application/json",
      "{\"error\":\"BME280 not detected\"}"
    );
    return;
  }

  float temperature = bme.readTemperature();
  float humidity = bme.readHumidity();
  float pressure = bme.readPressure() / 100.0F;

  float altitude = bme.readAltitude(
    SEA_LEVEL_PRESSURE_HPA
  );

  if (isnan(temperature) ||
      isnan(humidity) ||
      isnan(pressure) ||
      isnan(altitude)) {

    server.send(
      503,
      "application/json",
      "{\"error\":\"Invalid sensor reading\"}"
    );
    return;
  }

  String json = "{";

  json += "\"temperature\":";
  json += String(temperature, 2);

  json += ",\"humidity\":";
  json += String(humidity, 2);

  json += ",\"pressure\":";
  json += String(pressure, 2);

  json += ",\"altitude\":";
  json += String(altitude, 2);

  json += "}";

  server.send(
    200,
    "application/json",
    json
  );
}

// ---------------- Dashboard Handler ----------------
void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

// ---------------- Find BME280 ----------------
bool initializeBME280() {

  Wire.begin(SDA_PIN, SCL_PIN);

  Serial.println("Searching for BME280...");

  if (bme.begin(0x76, &Wire)) {
    sensorAddress = 0x76;
    Serial.println("BME280 found at 0x76");
    return true;
  }

  if (bme.begin(0x77, &Wire)) {
    sensorAddress = 0x77;
    Serial.println("BME280 found at 0x77");
    return true;
  }

  Serial.println("BME280 not detected");
  return false;
}

// ---------------- Setup ----------------
void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("ESP32 Wi-Fi Smart Weather Station");

  sensorFound = initializeBME280();

  if (sensorFound) {

    // Sensor sampling configuration
    bme.setSampling(
      Adafruit_BME280::MODE_NORMAL,
      Adafruit_BME280::SAMPLING_X2,
      Adafruit_BME280::SAMPLING_X16,
      Adafruit_BME280::SAMPLING_X1,
      Adafruit_BME280::FILTER_X16,
      Adafruit_BME280::STANDBY_MS_500
    );

    Serial.println("BME280 initialized successfully");

  } else {
    Serial.println("Check sensor wiring and I2C address.");
    Serial.println("Dashboard will report sensor unavailable.");
  }

  // Start Wi-Fi Access Point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("Wi-Fi Access Point Started");
  Serial.print("SSID: ");
  Serial.println(ssid);

  Serial.print("Dashboard IP: ");
  Serial.println(WiFi.softAPIP());

  // Start web server
  server.on("/", handleRoot);
  server.on("/data", handleData);

  server.begin();

  Serial.println("Web server started");
}

// ---------------- Main Loop ----------------
void loop() {

  server.handleClient();
}

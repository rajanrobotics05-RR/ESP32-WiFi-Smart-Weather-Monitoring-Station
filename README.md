# ESP32 Wi-Fi Smart Weather Monitoring Station

**Rajan Robotics – Vision to Reality**

## Project Overview

This project demonstrates a Wi-Fi-based weather monitoring station using an ESP32 DevKit V1 and BME280 environmental sensor.

The BME280 measures temperature, relative humidity and atmospheric pressure. The ESP32 reads these measurements through I²C communication and displays them on a smartphone-friendly web dashboard.

The ESP32 creates its own Wi-Fi access point, so the dashboard can be accessed locally without an internet connection.

## Features

- Real-time temperature monitoring
- Relative humidity monitoring
- Atmospheric pressure measurement
- Estimated altitude calculation
- Smartphone-friendly web dashboard
- Automatic sensor data refresh
- Wi-Fi Access Point operation
- No internet connection required

## Hardware Requirements

| Component | Quantity |
|---|---:|
| ESP32 DevKit V1 | 1 |
| BME280 sensor module | 1 |
| Breadboard | 1 |
| Jumper wires | As required |

## Circuit Connections

| BME280 | ESP32 |
|---|---|
| VIN / VCC | 3.3V |
| GND | GND |
| SDA | GPIO21 |
| SCL | GPIO22 |

The BME280 communicates with ESP32 using the I²C protocol.

Common BME280 I²C addresses are 0x76 and 0x77. The sketch attempts both addresses automatically.

Use a breakout board compatible with 3.3V logic. Do not connect a bare BME280 sensor directly to 5V.

## Software Requirements

- Arduino IDE
- ESP32 board package
- Adafruit BME280 Library
- Adafruit Unified Sensor Library

Install the libraries using Arduino IDE Library Manager:

1. Search for Adafruit BME280 Library and install it.
2. Search for Adafruit Unified Sensor and install it.

## Wi-Fi Configuration

The ESP32 creates its own Wi-Fi access point.

| Parameter | Value |
|---|---|
| SSID | Rajan_Robotics |
| Password | RR123456 |
| Dashboard | http://192.168.4.1 |
| Sensor | BME280 |
| Communication | I²C |

## How to Use

1. Connect the BME280 to ESP32 using the specified I²C connections.
2. Install the required Arduino libraries.
3. Select ESP32 Dev Module in Arduino IDE.
4. Upload the Arduino sketch.
5. Open Serial Monitor at 115200 baud.
6. Check whether the BME280 is detected.
7. Connect your smartphone to Rajan_Robotics.
8. Enter password RR123456.
9. Open http://192.168.4.1 in your browser.
10. View temperature, humidity, pressure and estimated altitude.
11. The dashboard refreshes the sensor readings automatically.

## Working Principle

1. ESP32 initializes the BME280 sensor.
2. The sensor measures temperature, humidity and atmospheric pressure.
3. ESP32 reads the sensor measurements using I²C.
4. ESP32 starts a Wi-Fi access point.
5. The web server provides the weather dashboard.
6. A smartphone connects to the ESP32 network.
7. The dashboard requests updated readings from ESP32 and displays them.

## Parameters Measured

| Parameter | Unit | Description |
|---|---|---|
| Temperature | °C | Ambient temperature |
| Relative humidity | % | Moisture content in air |
| Atmospheric pressure | hPa | Local atmospheric pressure |
| Estimated altitude | m | Pressure-based altitude estimate |

Altitude is calculated using a reference sea-level pressure. It is an estimate, not a surveyed elevation. For meaningful altitude readings, configure the local sea-level pressure.

## Applications

- Educational weather stations
- Environmental monitoring prototypes
- Smart campus projects
- IoT sensor demonstrations
- Indoor climate monitoring
- Embedded systems laboratory experiments

## Learning Outcomes

- BME280 sensor interfacing
- I²C communication
- Temperature measurement
- Relative humidity measurement
- Atmospheric pressure measurement
- Pressure-based altitude estimation
- ESP32 Wi-Fi Access Point configuration
- Web server development
- Live sensor data visualization

## Troubleshooting

### BME280 not detected
- Check SDA and SCL connections.
- Confirm 3.3V supply and common GND.
- Check whether the sensor address is 0x76 or 0x77.
- Verify that the module is actually BME280, not BMP280.

### Dashboard does not open
- Connect to the Rajan_Robotics Wi-Fi network.
- Check that the ESP32 access point has started.
- Open http://192.168.4.1.

### Readings are incorrect
- Allow the sensor to stabilize.
- Keep the sensor away from direct sunlight and heat sources.
- Avoid touching the sensor during measurements.
- Check the sensor breakout board and wiring.

## Project Information

**Project Number:** 25  
**Project Name:** ESP32 Wi-Fi Smart Weather Monitoring Station  
**Controller:** ESP32 DevKit V1  
**Sensor:** BME280  
**Communication:** I²C  
**SDA:** GPIO21  
**SCL:** GPIO22  
**Organisation:** Rajan Robotics  
**Tagline:** Vision to Reality  
**Registration:** UDYAM-TN-27-0023934

## License

This project is provided for educational and demonstration purposes. You may adapt it for learning and non-commercial projects with appropriate attribution.

---
![ESP32 Wi-Fi Smart Weather Monitoring Station - Rajan Robotics](ESP32_WiFi_Smart_Weather_Monitoring_Station.png)
---

**Rajan Robotics – Vision to Reality**

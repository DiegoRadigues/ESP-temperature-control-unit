# ESP32 Garage Heater PID Controller

Smart garage heating controller based on ESP32 with PID regulation, dual
SSR power control, safety timer, and embedded web interface.

## Overview

This project implements a high-power temperature control system designed
to heat a garage using two reclaimed heating elements.

It combines: - PID regulation - Embedded web interface - Physical
controls (potentiometers and OLED) - Safety mechanisms (timer, fail-safe
behavior)

The system is autonomous and accessible locally via WiFi.

## Features

-   Real-time temperature monitoring (BME280)
-   Adjustable setpoint (5°C to 28°C)
-   Safety timer (0 to 180 minutes)
-   PID control loop (Kp, Ki, Kd tunable)
-   Dual SSR control (2000W total load)
-   Low-frequency PWM (10s cycle)
-   Embedded web interface
-   OLED display
-   Physical controls
-   Local web server hosted on ESP32

## Power Specifications

-   Voltage: 230V AC
-   Load: 2 x 1000W
-   Total power: 2000W
-   Current: \~9A

## Hardware

-   ESP32 DevKit V1
-   2 x SSR-25DA
-   BME280 sensor
-   OLED SSD1306 display
-   Potentiometers (B10K)
-   Hi-Link 5V power module
-   ABS enclosure

## System Architecture

Inputs: - BME280 sensor - Setpoint potentiometer - Timer potentiometer

Processing: - PID algorithm

Outputs: - SSR control - OLED display - Web interface

## Control Logic

1.  Read inputs
2.  Compute PID
3.  Apply PWM to SSR
4.  Update display and UI

## Web Interface

-   Responsive design
-   Real-time data
-   Setpoint and duration control
-   Countdown timer
-   24h graph

## Safety

-   Ground all metal parts
-   Use 2.5 mm² wires
-   Use heat sinks for SSR
-   Isolate high and low voltage
-   Use proper enclosure

Fail-safe recommendations: - Stop heating if sensor fails - Clamp
output - Timer overrides heating

## PID Tuning

Dead time test: Measure time to increase 0.1°C

Gain test: Run at 50% for 30 minutes

SSR stress test: Check heat after 20 minutes

## Bill of Materials

-   ESP32: 12.99 €
-   SSR: 14.05 €
-   Enclosure: 10.63 €
-   Potentiometers: 8.49 €
-   BME280: 8.99 €
-   OLED: 6.50 €
-   Power supply: 5.50 €

Total: 67.15 €

## Project Structure

/firmware server.ino

/web index.html

/docs wiring.png

## Getting Started

1.  Flash ESP32
2.  Configure WiFi
3.  Upload code
4.  Access via browser

## License

MIT

## Author

Diego Radigues

## Disclaimer

This project involves high voltage. Use at your own risk.

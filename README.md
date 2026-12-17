# ESP32 UART Command Parser (`STATUS` Telemetry)

> Part of the **ESP8266 / ESP32 UART Serial Communication** repository (see `main` for Master-Slave inter-board UART).

## Problem Statement
Implement a serial command parser on the ESP32 over UART: when the user sends `"STATUS"` via the Serial Monitor, the microcontroller parses the command and replies with its current system uptime.

## Outputs
![Circuit](docs/images/uart-parser-circuit.png)
![STATUS Response](docs/images/uart-status-response.png)

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
- Wokwi Circuit Diagram: [`diagram.json`](diagram.json)
- Wokwi Config: [`wokwi.toml`](wokwi.toml)

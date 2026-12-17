# ESP8266 / ESP32 UART Serial Communication & Inter-Board Control

UART (Universal Asynchronous Receiver/Transmitter) serial communication implementations using **PlatformIO** and **Wokwi**.

> **Branch Overview:**
> - `main` — **Master-Slave UART Inter-Board Control** (Push button on Master ESP8266 -> UART TX/RX -> LED control on Slave ESP8266)
> - [`variant/uart-command-parser`](../../tree/variant/uart-command-parser) — **UART `STATUS` Command Parser & Uptime Telemetry**

---

## Problem Statement
Design a dual-microcontroller system using two **ESP8266 (NodeMCU)** boards connected via **UART** (`TX <-> RX` with common `GND`). One board acts as the **Master** (reading a push button) and the other acts as the **Slave** (controlling an LED) so that button state changes on the Master are transmitted serially to toggle the Slave's LED in real time.

---

## Hardware & Output Screenshots
![UART Hardware Wiring](docs/images/uart-hardware-wiring.jpeg)
![Master-Slave LED Control](docs/images/uart-master-slave-led.jpeg)
![Serial Output](docs/images/uart-serial-output.jpeg)

---

## Project Files
- Firmware Source: [`src/main.cpp`](src/main.cpp)
- PlatformIO Config: [`platformio.ini`](platformio.ini)
- Wokwi Circuit Diagram: [`diagram.json`](diagram.json)
- Wokwi Config: [`wokwi.toml`](wokwi.toml)

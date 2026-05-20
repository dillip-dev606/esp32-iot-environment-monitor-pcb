# ESP32-Based IoT Environmental Monitoring Node PCB

## Overview

This project is a custom-designed IoT Environmental Monitoring Node PCB developed using the ESP32-WROOM-32 microcontroller and BME680 environmental sensor.

The PCB was designed in KiCad as a practical embedded hardware and PCB design learning project. The system supports environmental sensing, USB-C power and programming, Li-ion battery charging, automatic power switching, battery monitoring, and embedded power management.

This was my first complete custom PCB design project as an Electronics and Communication Engineering (ECE) fresher to gain hands-on experience in embedded systems, PCB design, and IoT hardware development.

---

# Features

* ESP32-WROOM-32 based custom hardware design
* BME680 environmental sensor integration

  * Temperature sensing
  * Humidity sensing
  * Pressure sensing
  * Gas sensing
* USB Type-C interface

  * Power input
  * ESP32 programming
* CP2102N USB-to-UART interface
* Li-ion battery charging support
* Automatic switching between USB power and battery power
* AP2112K low-dropout 3.3V voltage regulation
* Battery voltage monitoring using ESP32 ADC
* Low battery indication system
* Charging and power status LEDs
* Reset and Boot buttons
* 2-layer PCB design with ground plane implementation

---

# Hardware Components

| Component        | Description                                  |
| ---------------- | -------------------------------------------- |
| ESP32-WROOM-32   | Main WiFi + Bluetooth MCU                    |
| BME680           | Environmental sensor                         |
| CP2102N          | USB-to-UART converter                        |
| MCP73871         | Battery charger and power-path management IC |
| AP2112K-3.3      | 3.3V LDO regulator                           |
| USB Type-C       | Power and programming connector              |
| JST-PH Connector | Li-ion battery connector                     |

---

# PCB Design Highlights

* Custom schematic design using KiCad
* USB-C power and data integration
* Embedded power management architecture
* Li-ion charging and battery backup support
* Proper ESP32 boot and reset circuitry
* I2C communication implementation
* Ground plane and power routing optimization
* ERC/DRC validation and PCB rule checking
* Thermal via implementation under ESP32 ground pad

---

# Power Architecture

```text
USB-C 5V Input
        ↓
    MCP73871
        ↓
  Battery Charging
        ↓
 Automatic Power Switching
        ↓
      AP2112K
        ↓
       3.3V Rail
        ↓
 ESP32 + BME680 + Logic
```

---

# Battery Monitoring

The battery voltage is monitored using:

* ESP32 ADC
* resistor voltage divider
* low-battery indication LED

This allows:

* battery status monitoring
* low-power system management
* future deep-sleep optimization

---

# Communication Interfaces

| Interface | Purpose                     |
| --------- | --------------------------- |
| UART      | ESP32 programming/debugging |
| I2C       | BME680 communication        |
| USB 2.0   | Programming and power       |

---

# PCB Design Specifications

| Parameter          | Value                |
| ------------------ | -------------------- |
| PCB Layers         | 2                    |
| PCB Software       | KiCad                |
| Signal Trace Width | 0.3 mm               |
| Power Trace Width  | 0.5–1 mm             |
| Grounding          | Ground Plane         |
| USB Type           | USB-C USB2.0         |
| Power Source       | USB + Li-ion Battery |

---

# Design Challenges Faced

During this project, I learned and worked on:

* ESP32 boot configuration
* USB-C routing and CC resistor implementation
* Power-path management concepts
* Battery charging system design
* PCB trace routing
* Ground plane design
* Decoupling capacitor placement
* ERC/DRC debugging in KiCad
* Embedded hardware troubleshooting

---

# Skills Learned

## Embedded Hardware

* ESP32 hardware integration
* Power supply design
* USB interface design
* Battery management systems
* Sensor interfacing

## PCB Design

* Schematic creation
* PCB routing
* Ground plane implementation
* Trace width optimization
* Design rule validation

## Tools

* KiCad
* Embedded system design workflow
* Hardware debugging

---

# Project Images

## Schematic Design

(Add schematic screenshot here)

## PCB Layout

(Add PCB layout screenshot here)

## 3D PCB View

(Add 3D render screenshot here)


# Future Improvements

* Deep sleep optimization
* OTA firmware updates
* Cloud integration
* OLED display support
* Compact PCB revision
* Sensor expansion
* Power optimization
* IoT dashboard integration

---

# Learning Outcome

This project helped me gain practical experience in:

* Embedded systems
* PCB design
* Power electronics
* Hardware debugging
* IoT hardware architecture
* Real-world engineering workflow

It significantly improved my understanding of practical embedded hardware development as a fresher-level ECE project.

---

# Software Used

* KiCad
* Arduino IDE / ESP-IDF
* GitHub

---

# Author

Dillip Prasad

Electronics and Communication Engineering (ECE)

Embedded Systems | PCB Design | IoT | ESP32 | Hardware Design

---

# Disclaimer

This project was developed as a learning-oriented embedded hardware and PCB design project for educational and portfolio purposes.

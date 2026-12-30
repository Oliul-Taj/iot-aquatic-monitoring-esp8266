# IoT Aquatic Life Monitoring (ESP8266)

![MCU](https://img.shields.io/badge/MCU-ESP8266%20NodeMCU-E7352C)
![IoT](https://img.shields.io/badge/Dashboard-Blynk%202.0-23C48E)
![Course](https://img.shields.io/badge/RUET-ETE%203200%20(2022)-0a66c2)

A follow-up to my [automated aquarium](https://github.com/Oliul-Taj/automated-aquarium-system) project. Manual lab testing of pond or tank water is slow, so this system continuously measures temperature, pH, and total dissolved solids (TDS) and streams live readings to a Blynk 2.0 mobile dashboard. Built for ETE 3200 at RUET (*"IoT Based Smart Monitoring System to Examine Aquatic Life"*).

Built in 2021–2022; report submitted in August 2022.

<p align="center">
  <img src="images/pcb-layout.jpg" width="720" alt="ESP8266 water-quality monitor PCB layout">
</p>

## Status and comparison

- **Status:** Completed hardware and firmware prototype (ETE 3200, 2022); not deployed as a public service.
- **Collaboration:** Collaboration is invited — open an issue or pull request, or reach out via my [GitHub profile](https://github.com/Oliul-Taj).
- **Comparison:** Compared to [reef-pi](https://reef-pi.github.io/) and modular probe kits from [Atlas Scientific](https://atlas-scientific.com/), this system consolidates temperature, pH, and TDS sensing onto a single NodeMCU ESP8266 streaming to Blynk 2.0, removing the separate Arduino Uno used in [automated-aquarium-system](https://github.com/Oliul-Taj/automated-aquarium-system).

## What it measures
| Sensor | Pin | Notes |
|---|---|---|
| DS18B20 temperature probe | D5 (1-Wire) | Waterproof probe |
| pH module + probe | A0 | 10-sample average, calibration offset in code |
| Gravity TDS sensor | A1 | Converted to ppm in code |

Readings are pushed to Blynk 2.0 virtual pins over Wi-Fi via an ESP8266. The build followed an agile sprint plan and used a single-sided PCB layout suitable for home etching.

## Build photos and dashboard
| Assembled board | Etched PCB (bottom) |
|---|---|
| ![](images/board-assembled.jpg) | ![](images/pcb-etched.jpg) |

| PCB layout with dimensions | Blynk 2.0 dashboard |
|---|---|
| ![](images/pcb-layout-clean.jpg) | ![](images/blynk-dashboard.jpg) |

| PCB design | ESP8266 NodeMCU pinout |
|---|---|
| ![](images/pcb-design.jpg) | ![](images/esp8266-pinout.jpg) |

## Running it
1. Install the **Blynk**, **OneWire**, and **DallasTemperature** libraries in the Arduino IDE.
2. Add your own Blynk template ID, auth token, and Wi-Fi credentials in the sketch (left blank in this repo).
3. Flash to the ESP8266 NodeMCU and open the Blynk 2.0 dashboard.

## Documentation
- [ETE 3200 project report (PDF)](docs/ETE3200-project-report.pdf)
- [PCB layout (PDF)](docs/pcb.pdf)

## Repository structure
```text
├── docs/
│   ├── ETE3200-project-report.pdf
│   └── pcb.pdf
├── firmware/
│   ├── acqua_esp8266/           # Main sketch: temperature + pH + TDS
│   ├── taj_1/                   # Earlier version
│   └── TDS_sensor_with_Blynk2.0/# TDS sensor test sketch
├── images/                      # PCB layouts, etched/assembled boards, Blynk dashboard, pinout
├── LICENSE
└── README.md
```

# IoT Aquatic Life Monitoring (ESP8266)

A follow-up to my [automated aquarium](https://github.com/Oliul-Taj/automated-aquarium-system) project. Testing pond or tank water usually means taking samples to a lab, which is slow. This system measures temperature, pH and total dissolved solids (TDS) continuously and sends them to a Blynk 2.0 dashboard so the readings can be checked from a phone. It was my ETE 3200 project at RUET, written up as "IoT Based Smart Monitoring System to Examine Aquatic Life".

Built in 2021–2022, report submitted in August 2022.

![PCB layout](images/pcb-layout.jpg)

## What it measures
| Sensor | Pin | Notes |
|---|---|---|
| DS18B20 temperature probe | D5 (1-Wire) | waterproof version |
| pH module + probe | A0 | 10-sample average, calibration offset in code |
| Gravity TDS sensor | A1 | converted to ppm in code |

Readings go to Blynk 2.0 virtual pins through an ESP8266. I used an agile, sprint-style plan for the build and kept the PCB single-sided so it could be etched at home.

## Repo layout
```
firmware/acqua_esp8266/            main sketch: temperature + pH + TDS
firmware/taj_1/                    earlier version
firmware/TDS_sensor_with_Blynk2.0/ TDS sensor test with Blynk 2.0
docs/ETE3200-project-report.pdf    full project report
docs/pcb.pdf                       PCB layout
```

![PCB design](images/pcb-design.jpg)

## Running it
1. Install Blynk, OneWire and DallasTemperature in the Arduino IDE.
2. Put your own Blynk template ID, auth token and Wi-Fi name and password in the sketch (they are blank here).
3. Flash and open the Blynk dashboard.

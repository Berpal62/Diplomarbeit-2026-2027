# Berzan Kayan — Embedded & IoT Projects

Student at an Austrian **HTL for Electronics and Technical Computer Science** (final year, Matura 2026/27).
I like building things where hardware, networks and software meet: microcontrollers that talk to the
cloud, smart-home systems, and a voice assistant that runs on my own hardware.

<p align="center">
  <img src="assets/alfred/tv-dashboard-mitternacht.jpg" width="49%" alt="ALFRED TV dashboard">
  <img src="assets/autoven/app-live-data.png" width="20%" alt="Autoven app showing live data from my ESP32">
  <img src="assets/smart-relay/mqtt-explorer.png" width="28%" alt="MQTT test of the smart relay">
</p>

## Projects

| Project | What it is | My part | Status |
|---|---|---|---|
| [**Autoven** — diploma thesis](projects/autoven-diploma-thesis.md) | A conventional built-in oven retrofitted with an ESP32, thermocouples and a camera so it detects on its own when meat is done and switches off | Software: sensor acquisition, control logic, ESP32 ↔ cloud backend | In progress (submission April 2027) |
| [**Smart Relay**](projects/smart-relay.md) — 4th-year project | DIN-rail smart relay: ESP8266 controlled from Home Assistant over MQTT | Software and integration: firmware, Wi-Fi provisioning, MQTT, Home Assistant | Submitted June 2026 |
| [**ALFRED**](projects/alfred.md) — private project | Voice assistant inspired by J.A.R.V.I.S.: local speech recognition, face recognition, LLM with tools, TV dashboard | Everything (solo project) | In daily use, Raspberry Pi port prepared |

## Highlights

- **End-to-end IoT chain built and tested:** my ESP32 sends live sensor data to a Firebase Realtime
  Database and receives start/stop commands from a mobile app in under 2 seconds
  ([code](code/autoven-firebase-poc/)).
- **Systematic debugging of embedded systems:** traced failures layer by layer (power → boot mode →
  Wi-Fi → MQTT → GPIO → relay) instead of guessing, and documented every fault with cause and fix.
- **Engineering decisions with reasons:** chose type-K thermocouples with MAX31855 over a NTC/ADC
  circuit, ESP-NOW between the two ESP32 boards so the browning value arrives even without Wi-Fi,
  MQTT instead of a web server on the ESP8266.
- **Local AI on limited hardware:** speech-to-text (faster-whisper on GPU, streaming Kroko/sherpa-onnx on CPU),
  text-to-speech (Piper) and face recognition (OpenCV YuNet + SFace) all run offline; measured
  wake-word accuracy with my own voice (8/8 detected, 0 false alarms) before switching models.
- **Team workflow:** shared Obsidian vault in Git with daily reports, decision log and automatic sync
  for the two-person diploma team.

## Skills

| Area | Tools and technologies |
|---|---|
| Microcontrollers | ESP32 (DevKit, XIAO ESP32-C3, ESP32-CAM), ESP8266-01S, Arduino, PlatformIO, C/C++ |
| Interfaces & protocols | SPI, UART, GPIO, MQTT, HTTP/REST, ESP-NOW, Wi-Fi (WPA2-PSK / 802.1X), HDMI-CEC, CalDAV |
| Sensors & measurement | Type-K thermocouples + MAX31855, DHT22, camera-based colour measurement, multimeter, oscilloscope |
| Cloud & backend | Firebase Realtime Database (REST), Mosquitto, Home Assistant OS |
| Python | Audio pipelines, OpenCV, LLM tool calling (OpenAI-compatible API), small HTTP servers |
| Linux & devices | Raspberry Pi OS, Ubuntu Server, Docker basics, shell scripts |
| Documentation | LaTeX, Markdown, Mermaid diagrams, Git/GitHub |
| AI-assisted development | Claude Code and ChatGPT for drafting, reviewing and debugging. I test and explain everything that goes into my projects |

## About this repository

This is a showcase. The full source of the diploma thesis is in a private team repository, and
ALFRED's code stays private because it is connected to personal data. Photos and screenshots are
from the real projects. Network names and addresses are blacked out.

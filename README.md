# Autoven — Diploma Thesis (2026/27)

**Berzan Kayan** · HTL for Electronics and Technical Computer Science, Austria

**HTL diploma thesis, class 5AHELS, school year 2026/27** · team of two · submission April 2027
**My part:** software-based work: sensor acquisition, control logic, and the backend between the oven and the app.
**Partner's part:** hardware: schematic, PCB, power supply, mechanical integration.

> **Status (November 2026):** concept, oven analysis, part selection and draft schematic are done.
> The cloud connection works end to end. Temperature and browning measurement and the control
> loop are in the proof-of-concept phase. This page shows the plan and what already runs.

<p align="center"><img src="assets/autoven/oven-front.jpg" width="60%" alt="The Siemens built-in oven used for the project"></p>

## The problem

When you cook meat in an oven, you cannot see from the outside when it is done. You open the door,
guess, or use a separate thermometer. Autoven turns a normal built-in Siemens oven into one that **knows when the meat is done and switches itself off**.

Two measurements decide this:

1. **Core temperature.** The meat is done when the core has stayed at **at least 72 °C for 2 minutes**.
   The German Federal Institute for Risk Assessment (BfR) recommends 70 °C for 2 minutes. We add 2 °C
   for the measurement tolerance of the thermocouple.
2. **Browning.** A camera behind the glass measures how much the surface colour has changed since the
   start. The meat must reach browning level 3 of 4.

If something goes wrong (oven above 350 °C, sensor broken, firmware crash), a **panic mode** switches
the heating off immediately, and the oven stays off until someone is there.

## System architecture

```mermaid
flowchart LR
  subgraph Oven["Inside the oven"]
    K["Type-K probe<br/>(meat core)"] --> M1[MAX31855]
    O["Type-K probe<br/>(oven air)"] --> M2[MAX31855]
    CAM["ESP32-CAM<br/>browning level 1–4"]
  end
  M1 -- SPI --> ESP["Main ESP32<br/>measures · decides · switches"]
  M2 -- SPI --> ESP
  CAM -- "ESP-NOW (no router needed)" --> ESP
  ESP -- GPIO --> R["Relay<br/>bridges mode switch contacts"]
  R --> H[Heating]
  ESP -- "HTTPS / REST" --> FB[("Firebase<br/>Realtime Database")]
  FB <--> APP["Mobile app<br/>live values · start / stop"]
```

Key design decisions and the reasons for them:

| Decision | Alternatives considered | Why |
|---|---|---|
| **Type-K thermocouples + MAX31855** for core and oven temperature *(my decision)* | NTC thermistor with ADC/ADS1115 | Covers the full oven range up to the panic limit, digital SPI output, built-in sensor-fault detection. Trade-off: about ±2 °C accuracy, compensated by the 72 °C target |
| **Two ESP32s connected over ESP-NOW** *(my decision)* | Camera ESP sends directly to Firebase | The camera uses almost all pins of its board. ESP-NOW works without Wi-Fi, so the browning value still reaches the main ESP32 if the router fails |
| **Switch-off decision only on the oven** | App or cloud can switch the oven | Safety: if Wi-Fi or the cloud fails, the oven must still switch off. The app can start and stop, but cannot restart after a panic |
| **Relay bridges two contacts of the original mode switch** | Switching the heating elements directly | The original oven wiring and thermostat stay intact. When there is no power, the relay is open and the oven is off ("fail-safe") |
| **Firebase Realtime Database over REST** | Own server, MQTT broker | No server to run, free tier, the app framework supports it directly |

## How the oven works: analysis before modification

Before changing anything, we took the oven apart, measured it, and traced the wiring of the
cam switch and the control board, so we knew exactly where we could connect safely.

<p align="center">
  <img src="assets/autoven/cam-switch.jpg" width="45%" alt="Cam switch and wiring inside the oven">
  <img src="assets/autoven/control-board-analysis.jpg" width="45%" alt="Original control board with marked contacts">
</p>

## What already runs: ESP32 ↔ cloud ↔ app

The backend between the oven and the app is my part. I built and tested a proof of concept on a
**Seeed XIAO ESP32-C3**:

- Sends live values (`coreTemp`, `ovenTemp`, `state`, `runningSec`) to `autoven/live` every 10 s,
  with a server timestamp.
- Polls `autoven/control` every 2 s for **start / stop** commands from the app, and ignores old
  commands from before the boot.
- Stores a history entry with timestamp every 10 s while cooking.
- Second version reads a **real DHT22 sensor** instead of random values. If the sensor fails, the
  ESP32 sends nothing, so the app shows "offline" instead of wrong data.

**Results:**
- 9 of 9 transmissions arrived over a phone hotspot.
- Start/stop commands from the app arrived in under 2 s.
- End-to-end test with my teammate's app in the Android emulator: values updated every 10 s.

<p align="center"><img src="assets/autoven/app-live-data.png" width="30%" alt="App showing live data from the ESP32 (connected, core temperature, state, runtime)"></p>

Code: [`code/autoven-firebase-poc`](code/autoven-firebase-poc/)

## Next steps (proof-of-concept plan)

| Test | Goal |
|---|---|
| A — Temperature | Read two MAX31855, detect broken probes, calibrate in ice water and boiling water |
| B — Browning | Average colour of the meat area compared with the start image, thresholds for 4 levels, behind oven glass |
| C — Relay switch-off | No power = off, reset = off, crash = off, over-temperature = off (low voltage only) |
| D — Communication | ESP-NOW camera → main ESP32 and main ESP32 → Firebase together, measure drop-outs and delay |
| E — Full test | A to D together on the bench, then in the oven under supervision |

<p align="center"><img src="assets/autoven/wiring-poc-temperature.png" width="75%" alt="Wiring plan for the temperature test: ESP32 DevKit and two MAX31855 on a shared SPI bus"></p>

## Related project work

Next to the thesis, the same team is building the **companion mobile app**. I am responsible for the data layer:
the Firebase data structure (`live`, `control`, `history`), how commands and measurements flow,
login and security rules, and push notifications for panic mode and "3 minutes left".

## What I am learning from it

- Safety comes before features. Every function was first asked "what happens if this fails?"
- Measure first, decide second. The type-K decision came from comparing ranges and tolerances, not from what looked easier.
- Write decisions down with the reason. With two people and two projects, the decision log saved us many discussions.

## Technologies

ESP32 (DevKit, XIAO ESP32-C3, ESP32-CAM) · C/C++ with Arduino and PlatformIO · SPI · ESP-NOW ·
type-K thermocouples with MAX31855 · Firebase Realtime Database (REST) · Git and Obsidian for team
documentation · LaTeX

## About this repository

This is a public overview of my part of the thesis. The full documentation and the hardware files
are in a private team repository. Photos and screenshots are from the real project.

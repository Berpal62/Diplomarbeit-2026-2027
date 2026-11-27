# Smart Relay — 4th-Year Project

**HTL project work, class 4AHELS, 2025/26** · team of two · submitted June 2026
**My part:** software and integration: Home Assistant setup, ESP firmware, Wi-Fi provisioning, MQTT.
**Partner's part:** hardware: prototype, PCB design and assembly.

## Goal

A compact smart relay that fits in a **DIN-rail enclosure** in a distribution board. The relay is
switched from a **Home Assistant** dashboard, and the commands travel over **MQTT** to an
**ESP8266-01S** that drives the relay through a GPIO pin. In principle this lets you control whole
circuits from your phone.

```mermaid
flowchart LR
  HA["Home Assistant<br/>dashboard"] -- "publish relay/set = ON" --> B[("Mosquitto<br/>MQTT broker")]
  B -- "deliver command" --> ESP["ESP8266-01S"]
  ESP -- GPIO --> R[Relay module] --> L[Load]
  ESP -- "publish relay/state" --> B
  B -- "state update" --> HA
  subgraph Pi["Raspberry Pi 4"]
    HA
    B
  end
```

## Why MQTT instead of a web server on the ESP

- The ESP8266 does not have to serve a web page, so the firmware stays small and simple.
- Home Assistant manages all states and commands in one place.
- Separate topics for **command** and **confirmed state** show if the relay really switched.
- More relays can be added on the same broker.
- Every layer can be tested on its own with a client such as MQTT Explorer.

| Topic | Direction | Payload | Meaning |
|---|---|---|---|
| `smartrelais/relay/set` | Home Assistant → ESP | ON / OFF | switch command |
| `smartrelais/relay/state` | ESP → Home Assistant | ON / OFF | confirmed relay state |
| `smartrelais/status` | ESP → broker | online / offline | availability (last will) |
| `smartrelais/debug` | ESP → test client | text / JSON | diagnostics during development |

## Proof that it works

The ESP joins the Wi-Fi network, gets an IP address and finishes booting (serial log, network name blacked out):

![Serial log of the ESP connecting to Wi-Fi](../assets/smart-relay/esp-serial-log.png)

Publishing and receiving the relay state over MQTT:

![MQTT Explorer showing the relay state topic](../assets/smart-relay/mqtt-explorer.png)

## Debugging, layer by layer

Most of the work was not writing code but finding out **why things did not work**. I split the
system into layers and tested each one on its own, from the bottom up:

```mermaid
flowchart TD
  A[Fault] --> B{Wi-Fi connected?}
  B -- No --> C[Check SSID, password, IP, hotspot]
  B -- Yes --> D{MQTT connected?}
  D -- No --> E[Check broker, port, credentials, topic]
  D -- Yes --> F{GPIO switches?}
  F -- No --> G[Check firmware, pin, active-high/low]
  F -- Yes --> H{Relay switches?}
  H -- No --> I[Check supply, common ground, relay module]
  H -- Yes --> J[System works]
```

Problems I found and fixed:

| Problem | Cause | Fix |
|---|---|---|
| ESP could not be flashed | GPIO0 not LOW at reset, TX/RX swapped | Correct boot levels, wiring checked |
| Could not tell which network the phone was on | ESP fallback access point and phone hotspot had similar names | Unique AP name, IP and mode printed over serial |
| No connection in the school network | School uses **WPA2-Enterprise (802.1X)** with identity and certificates | Used a controlled hotspot for reproducible tests |
| MQTT message arrived, relay did not switch | Relay input **active-low vs. active-high**, missing common ground | GPIO tested alone with a blink program, measured with a multimeter |

## What I learned

- The ESP8266-01S has boot-critical pins (GPIO0, GPIO2), so the pin plan matters before soldering.
- UART is for flashing and debugging only. In a closed enclosure, the device must work over Wi-Fi alone.
- A message arriving over the network does not prove that the hardware switched. A test only passes when
  a measurement or a state message confirms it.
- Planned improvements: automatic Wi-Fi/MQTT reconnect, watchdog, MQTT discovery, separate IoT VLAN.

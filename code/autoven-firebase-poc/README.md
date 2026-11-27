# Autoven: ESP32 ↔ Firebase proof of concept

Proof of concept for the backend of my diploma thesis ([Autoven](../../projects/autoven-diploma-thesis.md)).
Board: Seeed XIAO ESP32-C3 · sensor: DHT22 on D10 · PlatformIO / Arduino framework.
Code comments are in German.

What it does:
- Measures every 10 s and `PATCH`es the live values to `autoven/live` with a server timestamp.
- Polls `autoven/control` every 2 s for `start` / `stop` from the mobile app, ignoring commands from before boot.
- While cooking, `POST`s a timestamped measurement to the history every 10 s.
- Sends nothing if the sensor fails, so the app shows "offline" instead of wrong values.

Tested November 2026: real values (about 23 °C, 33–36 % humidity) arrived in Firebase, and commands from the app arrived in under 2 s.

**Known limits (on purpose for the test):** `setInsecure()` skips certificate checks, and the database
still runs with test rules. Before the real oven is connected, the plan is Firebase Authentication
with a separate ESP32 account and locked-down rules.

To run it: copy `src/geheim.example.h` to `src/geheim.h`, add your Wi-Fi and database host, then build and upload with PlatformIO.

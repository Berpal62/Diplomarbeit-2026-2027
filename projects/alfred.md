# ALFRED — Personal Voice Assistant

**Private project, since October 2026** · solo · Python · runs on a laptop (RTX 4050), Raspberry Pi 400 port prepared

A voice assistant inspired by J.A.R.V.I.S. It recognises me through the camera, greets me when I come
into the room, answers by voice, and knows me through my notes. The main goal: **fast answers and
low running costs**. Speech, hearing and vision run locally, and only the "thinking" uses a cloud LLM.

> The code is private because it is connected to personal data (notes, voice and face prints).
> This page describes how it works.

![ALFRED TV dashboard, "midnight" theme (demo data)](../assets/alfred/tv-dashboard-mitternacht.jpg)

## Architecture

```mermaid
flowchart LR
  MIC[Microphone] --> VAD["Silero VAD<br/>speech detection"]
  VAD --> STT["Speech-to-text<br/>faster-whisper (GPU)<br/>or Kroko streaming (Pi)"]
  STT --> WW{"Wake word<br/>'Alfred'?"}
  WW -- no --> X[discarded locally]
  WW -- yes --> LLM["LLM with tools<br/>(OpenAI-compatible API, streaming)"]
  CAM[Camera] --> FACE["Face recognition<br/>OpenCV YuNet + SFace"] --> LLM
  LLM <--> TOOLS["Tools: notes search, web search,<br/>reminders, school timetable, TV, phone"]
  LLM -- "sentence by sentence" --> TTS["Piper TTS<br/>(local)"] --> SPK[Speaker]
  LLM --> MEM[("Obsidian vault<br/>memory + conversation logs")]
```

| Part | How | Cost |
|---|---|---|
| Thinking | LLM over an OpenAI-compatible API (Grok, provider switchable) | a few cents per day, with a daily budget limit |
| Hearing | faster-whisper `small` on the GPU + Silero VAD · on the Pi: Kroko (sherpa-onnx) streaming | free, local |
| Speaking | Piper, German voice | free, local |
| Seeing | OpenCV YuNet (detection) + SFace (recognition) | free, local |
| Knowledge | Obsidian vault: always-loaded short profile + search on demand | free |

## Features

- **Wake word "Alfred".** Everything without the wake word is discarded immediately and never leaves the computer.
- **Greeting.** When the camera sees me after some time away, ALFRED greets me.
- **Speaker recognition.** Recognises me by my voice. When someone new talks to it, it asks for their name and remembers their voice (stored locally only).
- **Interruptible.** "Stop" or simply starting to talk cuts the answer off immediately.
- **Reminders and wake-up** with a morning briefing (weather, today's schedule), synced to the iPhone Reminders app through a small **CalDAV server** (Radicale).
- **Memory.** After each conversation, new facts are extracted and written to a memory note. Long conversations are summarised so every answer costs about the same.
- **16 tools** the LLM can call: search notes, read a web page, set reminders and wake-ups, look through the camera, school timetable (WebUntis), TV control, phone status and more.
- **Budget brake.** Above a daily cost limit it switches to a cheaper mode, and later to local-only answers.

## Fast answers

Response time was the top priority, so nothing blocking runs before the first spoken syllable:

- The LLM response is **streamed**, and each sentence is spoken as soon as it is complete.
- When a tool call is needed (for example searching notes), ALFRED says a short filler sentence first.
- Reactions to the bare wake word come from local phrases, so they are instant and free.
- The system prompt stays stable so the provider's **prompt caching** applies.

## Raspberry Pi mode

The Pi 400 has no GPU and is roughly 5× slower per core, so there is a `PI_MODE`:

- **Kroko streaming ASR** (71 MB) instead of Whisper. It transcribes while you speak, so the text is ready at the end of the sentence.
  I tested this with recordings of my own voice: wake word **8/8 detected, 0 false alarms**
  (own test-set recorder and comparison script).
- A smaller Piper voice (about 3× faster), and long sentences split at commas so speech starts earlier.
- A benchmark script measures the real speed on the Pi. A `--simulate-pi` mode estimates it on the laptop.

## TV dashboard

A full-screen web page (plain HTML/CSS/JS, no framework) on the TV via HDMI: clock, weather
(Open-Meteo), school box from WebUntis (tests, homework, cancelled lessons), today's nutrition from
Apple Health, and reminders. ALFRED turns the TV on and off over **HDMI-CEC** ("Alfred, turn on the TV"),
and on school days automatically, except on public holidays and school holidays (OpenHolidays API).
A "private" command hides personal boxes when guests are there.

Animated themes follow the time of day (sunrise, sunset, night):

![ALFRED TV dashboard, "wind" theme (demo data)](../assets/alfred/tv-dashboard-wind.jpg)

## Privacy by design

- Audio without the wake word, camera images, and voice and face prints never leave the device.
- The TV shows only *who* sent a message and how many, never the message text, because others in the room can see it.
- Secrets live in `.env`. Models and biometric data are excluded from Git.

## Numbers

- About **5,500 lines** of Python, shell and HTML/JS
- 22 modules, 13 setup and test tools
- Built from October to November 2026

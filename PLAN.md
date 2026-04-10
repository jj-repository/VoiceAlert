# VoiceAlert — Emergency Voice Alert System for Elderly

## Goal

Wall-mounted / tabletop device that listens for a configurable wake word ("hilfe", "help") and instantly alerts a remote receiver in another house + sends push notification to phone. Designed for elderly who may fall without phone nearby.

## Architecture

```
ELDER'S HOUSE                         YOUR HOUSE

┌──────────┐                          ┌──────────┐
│ ESP32-S3 │                          │ ESP32-S3 │
│ SENDER   │──WiFi──┐                │ RECEIVER │──▶ Speaker (alarm)
│ + Mic    │        │         ┌──WiFi──│          │
│ + Buzzer │        │         │       └──────────┘
└──────────┘        ▼         │
              ┌──────────┐    │       ┌──────────┐
              │ HiveMQ   │────┘       │ ntfy.sh  │──▶ Phone push
              │ (MQTT)   │            │          │   (urgent priority,
              └──────────┘            └──────────┘    bypasses DND)
                    │                      ▲
                    └──────────────────────┘
                    Sender hits BOTH on trigger
```

### Signal Flow

1. Elder says wake word
2. ESP32 Porcupine detects it on-device (no cloud)
3. ESP32 sender does two things in parallel:
   - MQTT publish to HiveMQ cloud broker → ESP32 receiver subscribes → plays loud alarm through speaker
   - HTTP POST to ntfy.sh → phone push notification (urgent priority, bypasses DND)
4. Sender plays confirmation beep via active buzzer

## Hardware

### Sender (Elder's House)

| Part | Model | Specs | Notes |
|------|-------|-------|-------|
| MCU | ESP32-S3-DevKitC-1-N16R8 | 16MB Flash, 8MB PSRAM, dual USB-C (UART + OTG) | Extra memory for Porcupine model + audio buffer |
| Microphone | ICS-43434 I2S breakout | 65 dB SNR, -26 dBFS sensitivity, ~5-7m range | Better than INMP441 (61 dB SNR). I2S digital, no DAC noise |
| Buzzer | 3.3V active buzzer module | 3-pin (VCC, GND, Signal), ~85dB | Confirmation beep on wake word detection |
| Power | USB-C wall charger | 5V 1A sufficient | Wall-powered, battery variant planned later |

### Receiver (Your House)

| Part | Model | Specs | Notes |
|------|-------|-------|-------|
| MCU | ESP32-S3-DevKitC-1-N16R8 | Same as sender | Receives MQTT, drives speaker |
| Amplifier | MAX98357A I2S amp | Up to 3W @ 4Ω, ~2W @ 8Ω | I2S digital input, no DAC needed |
| Speaker | CQRobot CQR0508 | 3W 8Ω, enclosed, JST connector | Stereo enclosed, decent volume for room alarm |
| Power | USB-C wall charger | 5V 1A sufficient | Always-on |

### Prototyping

| Part | Notes |
|------|-------|
| 2x MB-102 breadboard (830 points) | One per ESP32. DevKitC-1 is wide, needs full-size board |
| Dupont jumper wire kit (M-M, M-F, F-F) | All three types needed |
| 2x USB-C cables + chargers | Power + development |

## Software Stack

### Framework

- **ESP-IDF** or **Arduino framework via PlatformIO** — decision: Arduino+PlatformIO for faster prototyping, can migrate to ESP-IDF later if needed
- **PlatformIO** in VS Code for build/flash/monitor

### Wake Word Detection

- **Picovoice Porcupine** — on-device wake word engine
  - Runs on ESP32-S3 (Cortex-based, supported)
  - Free tier: 3 custom wake words
  - No cloud dependency — critical for reliability
  - Custom wake word: "hilfe" or "help me" (2+ syllables = fewer false positives than single "help")
  - Model stored in flash (N16 = plenty of room)

### Communication

- **MQTT**: Paho / Arduino PubSubClient → HiveMQ Cloud (free tier, 100 connections, TLS)
  - Topic: `voicealert/<device_id>/alert`
  - Payload: `{ "device": "wohnzimmer", "timestamp": <epoch>, "word": "hilfe" }`
  - QoS 1 (at least once delivery)

- **ntfy.sh**: HTTP POST from ESP32
  - Topic: unique unguessable string (e.g., `voicealert-<random>`)
  - Priority: `urgent` (bypasses Android DND)
  - Title: "NOTFALL"
  - Body: room name + timestamp

### Audio Processing (Sender)

- I2S microphone input → ring buffer
- Digital gain + noise gate before wake word engine (extends effective mic range ~1-2m)
- Porcupine processes audio frames continuously
- On detection → trigger MQTT + ntfy + buzzer

### Alarm Playback (Receiver)

- MQTT subscription, always connected
- On message → play alarm tone via I2S → MAX98357A → speaker
- Alarm: pre-generated PCM/WAV tone stored in flash, or synthesized sine wave
- Plays until acknowledged (button press or timeout)

## Pin Wiring (Planned)

### Sender

| ESP32-S3 Pin | Connected To | Notes |
|-------------|-------------|-------|
| GPIO 4 | ICS-43434 SCK (BCLK) | I2S bit clock |
| GPIO 5 | ICS-43434 WS (LRCLK) | I2S word select |
| GPIO 6 | ICS-43434 SD (DOUT) | I2S data |
| 3V3 | ICS-43434 VDD | Power |
| GND | ICS-43434 GND | Ground |
| GPIO 7 | Buzzer Signal | Confirmation beep |
| 3V3 | Buzzer VCC | Power |
| GND | Buzzer GND | Ground |

### Receiver

| ESP32-S3 Pin | Connected To | Notes |
|-------------|-------------|-------|
| GPIO 4 | MAX98357A BCLK | I2S bit clock |
| GPIO 5 | MAX98357A LRC | I2S word select |
| GPIO 6 | MAX98357A DIN | I2S data |
| 3V3 | MAX98357A VIN | Power (or 5V from USB for more volume) |
| GND | MAX98357A GND | Ground |
| MAX98357A Speaker+ | CQR0508 + | Speaker wire |
| MAX98357A Speaker- | CQR0508 - | Speaker wire |

## Configuration

Stored in NVS (Non-Volatile Storage) on ESP32:

```
wifi_ssid: "..."
wifi_password: "..."
mqtt_broker: "broker.hivemq.com"
mqtt_port: 8883
mqtt_user: "..."
mqtt_pass: "..."
mqtt_topic: "voicealert/wohnzimmer/alert"
ntfy_topic: "voicealert-<unique>"
device_name: "wohnzimmer"
wake_word: "hilfe"  # or index into Porcupine model
```

## False Positive Mitigation

- Use 2-syllable wake phrase ("hilfe" or "help me") — significantly fewer false triggers than single "help"
- Software noise gate: ignore triggers when ambient noise is too high (TV volume spike)
- Cool-down timer: minimum 30 seconds between alerts (configurable)
- Optional: sender plays beep + waits 5 seconds, listens for "cancel" / "abbruch" before sending alert
  - Decision: implement in v2. v1 sends immediately — better safe than sorry for elderly

## Multi-Room Expansion (Future)

- One sender ESP32 per room, each with unique `device_name` in config
- All publish to same MQTT broker, different subtopics
- Receiver shows which room triggered
- Wall-powered units: USB-C in each room
- Battery unit: for bathroom or areas without outlet (separate design phase)
- Firmware identical across all senders, only NVS config differs

## Phases

### Phase 1 — MQTT + ntfy Pipeline (no mic yet)
- Set up PlatformIO project
- ESP32 sender: connect WiFi, publish MQTT on button press
- ESP32 receiver: subscribe MQTT, play alarm tone via I2S speaker
- ntfy.sh integration: HTTP POST on trigger
- Test full pipeline end-to-end with physical button as trigger

### Phase 2 — Wake Word Integration
- Integrate Picovoice Porcupine on sender
- I2S microphone input + audio processing
- Replace button trigger with voice trigger
- Tune sensitivity, test false positive rate

### Phase 3 — Hardening
- Reconnection logic (WiFi drop, MQTT disconnect)
- Watchdog timer (auto-reboot on hang)
- Heartbeat system: sender pings every N minutes, receiver alerts if heartbeat missed (device offline = also emergency)
- OTA firmware updates over WiFi
- Power: LiPo battery backup design for sender

### Phase 4 — Multi-Room
- Flash additional sender ESP32s
- Per-room NVS configuration
- Receiver identifies which room triggered

## WiFi Alternatives (Future, if needed)

| Method | Range | Cost | Notes |
|--------|-------|------|-------|
| ESP-NOW | ~200m | Free, built into ESP32 | Direct ESP32-to-ESP32, no router. Good fallback if WiFi dies, but only works same-network range |
| LoRa | 2-10km | ~8€ module | Cross-house without internet. Add-on module |
| GSM/LTE | Anywhere with cell signal | SIM7000G ~12€ + IoT SIM (1NCE: 10€/10 years) | Full independence. Direct SMS/call capability |

## Cost Summary

| Category | Cost |
|----------|------|
| Prototype (2x ESP32 + mic + amp + speaker + buzzer + breadboards + wires) | ~45€ |
| Services (MQTT broker + ntfy.sh) | Free |
| Per additional room sender | ~17€ (ESP32 + mic + buzzer) |

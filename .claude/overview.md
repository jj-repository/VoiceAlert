# Overview

Emergency voice alert for elderly. ESP32-S3 sender detects wake word → MQTT + ntfy.sh → ESP32-S3 receiver plays siren + phone notification.

**Version:** v0.01 (prototype, button trigger)

## Stack

- MCU: ESP32-S3-DevKitC-1-N16R8 (16MB flash, 8MB PSRAM)
- Framework: Arduino via PlatformIO
- Wake word: Picovoice Porcupine (Phase 2)
- MQTT: HiveMQ Cloud (free, TLS)
- Notification: ntfy.sh (free, urgent priority)

## Hardware

| Role | Parts |
|------|-------|
| Sender | ESP32-S3 + ICS-43434 mic + 3.3V buzzer |
| Receiver | ESP32-S3 + MAX98357A amp + CQR0508 speaker |

## File Structure

```
sender/          PlatformIO project — sender firmware
  src/main.cpp   WiFi + MQTT publish + ntfy POST + buzzer
  include/config.h  Credentials (not committed)
receiver/        PlatformIO project — receiver firmware
  src/main.cpp   WiFi + MQTT subscribe + I2S siren
  include/config.h  Credentials (not committed)
docs/            Assembly, soldering, wiring guides
PLAN.md          Architecture, phases, decisions
```

## Phases

1. MQTT + ntfy pipeline (button trigger) ← current
2. Porcupine wake word integration
3. Hardening (reconnection, watchdog, heartbeat, OTA)
4. Multi-room expansion

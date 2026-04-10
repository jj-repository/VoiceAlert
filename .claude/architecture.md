# Architecture

## Signal Flow

```
Wake word / button → MQTT publish (QoS 1) → receiver subscribes → I2S siren
                   → HTTP POST ntfy.sh    → phone push notification
```

Both channels fire in parallel. Either alone is sufficient.

## MQTT

- Broker: HiveMQ Cloud (free tier, 100 connections, TLS on port 8883)
- Topic: `voicealert/alert`
- Payload: `{"device":"<room>","time":<epoch>}`
- QoS 1 (at least once)
- TLS: `setInsecure()` for prototype, pin ISRG Root X1 for production

## ntfy.sh

- HTTP POST to `https://ntfy.sh/<topic>`
- Headers: Priority=urgent, Title=NOTFALL
- Bypasses Android DND

## I2S Audio

- Sender mic: ICS-43434 → I2S_NUM_0 RX (GPIO 4/5/6 = SCK/WS/SD)
- Receiver amp: I2S_NUM_0 TX (GPIO 4/5/6 = BCLK/LRC/DIN) → MAX98357A → speaker
- Sample rate: 44100 Hz, 16-bit mono
- Siren: alternating 800Hz/1200Hz sine, 500ms each

## Pin Map

| GPIO | Sender | Receiver |
|------|--------|----------|
| 0 | BOOT button (trigger) | BOOT button (silence) |
| 4 | ICS-43434 SCK | MAX98357A BCLK |
| 5 | ICS-43434 WS | MAX98357A LRC |
| 6 | ICS-43434 SD | MAX98357A DIN |
| 7 | Buzzer signal | — |
| 48 | RGB LED (built-in) | RGB LED (built-in) |

## Power

- Sender: 3V3 for mic + buzzer
- Receiver: 5V for MAX98357A VIN (louder), 3V3 for MAX98357A SD (enable)
- MAX98357A GAIN: floating = 9dB, tie to VIN = 15dB

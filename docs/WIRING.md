# Wiring Reference

## Sender (Elder's House)

### ICS-43434 Microphone → ESP32-S3

| ESP32-S3 Pin | ICS-43434 Pin | Wire Color (suggested) |
|-------------|---------------|----------------------|
| GPIO 4 | SCK | Orange |
| GPIO 5 | WS | Yellow |
| GPIO 6 | SD | Green |
| 3V3 | VDD | Red |
| GND | GND | Black |
| GND | L/R | Black (or jumper to GND) |

> L/R = channel select. GND = left channel. Must match firmware config (ONLY_LEFT).

### Active Buzzer → ESP32-S3

| ESP32-S3 Pin | Buzzer Module Pin | Wire Color |
|-------------|-------------------|------------|
| GPIO 7 | S (Signal) | White |
| 3V3 | VCC (+) | Red |
| GND | GND (-) | Black |

### Trigger Button

No wiring needed — using the built-in BOOT button (GPIO 0) on the DevKitC-1 board.

### Sender Breadboard Layout

```
                    USB-C (UART — for flashing)
                    ┌─────────┐
                    │  ESP32   │
           3V3  ←──┤1      40├──▶ GND
                    ┤2      39├
                    ┤3      38├
         GPIO 4 ←──┤4      37├
         GPIO 5 ←──┤5      36├
         GPIO 6 ←──┤6      35├
         GPIO 7 ←──┤7      34├
                    ┤         ├
                    ┤  (...)  ├
                    ┤         ├
                    └─────────┘

    ESP32 left side              Breadboard right side
    ───────────────              ─────────────────────
    3V3 ──red──────────────────▶ ICS-43434 VDD
                                 Buzzer VCC
    GND ──black────────────────▶ ICS-43434 GND
                                 ICS-43434 L/R
                                 Buzzer GND
    GPIO 4 ──orange────────────▶ ICS-43434 SCK
    GPIO 5 ──yellow────────────▶ ICS-43434 WS
    GPIO 6 ──green─────────────▶ ICS-43434 SD
    GPIO 7 ──white─────────────▶ Buzzer S
```

> Note: Exact ESP32 pin positions vary by board revision. Check the silkscreen
> labels printed on YOUR board. The GPIO numbers are what matter, not physical
> position.

---

## Receiver (Your House)

### MAX98357A Amplifier → ESP32-S3

| ESP32-S3 Pin | MAX98357A Pin | Wire Color | Notes |
|-------------|---------------|------------|-------|
| GPIO 4 | BCLK | Orange | I2S bit clock |
| GPIO 5 | LRC | Yellow | I2S word select |
| GPIO 6 | DIN | Green | I2S data |
| 5V | VIN | Red | 5V for maximum volume |
| GND | GND | Black | |
| 3V3 | SD | Blue | Enable pin (HIGH = active) |
| — | GAIN | (none) | Leave floating = 9dB gain |

> **SD pin is critical!** The MAX98357A breakout has a pull-down on SD.
> If you don't connect SD to 3V3, the amp stays in shutdown mode = no sound.
>
> **GAIN options:**
> - Floating (unconnected) = 9dB (default, good for testing)
> - Connected to GND = 3dB (quiet)
> - Connected to VIN = 15dB (loud — use this for alarm in production)

### Speaker → MAX98357A

| MAX98357A Pad | Speaker Wire | Notes |
|--------------|-------------|-------|
| Speaker + | CQR0508 + (red/marked) | Polarity matters for enclosed speaker |
| Speaker - | CQR0508 - (black) | |

> CQR0508 has JST PH 2.0 connector. Options:
> 1. Cut JST plug, strip wires, insert into MAX98357A screw terminals
> 2. Solder wires from JST to MAX98357A speaker pads
> 3. Use JST-to-dupont adapter (if available)

### Acknowledge Button

No wiring needed — using built-in BOOT button (GPIO 0) to silence alarm.

### Receiver Breadboard Layout

```
                    USB-C (UART — for flashing)
                    ┌─────────┐
                    │  ESP32   │
           3V3  ←──┤1      40├──▶ GND
            5V  ←──┤2      39├
                    ┤3      38├
         GPIO 4 ←──┤4      37├
         GPIO 5 ←──┤5      36├
         GPIO 6 ←──┤6      35├
                    ┤         ├
                    ┤  (...)  ├
                    ┤         ├
                    └─────────┘

    ESP32 left side              Breadboard right side
    ───────────────              ─────────────────────
    5V ──red───────────────────▶ MAX98357A VIN
    3V3 ──blue─────────────────▶ MAX98357A SD (enable)
    GND ──black────────────────▶ MAX98357A GND
    GPIO 4 ──orange────────────▶ MAX98357A BCLK
    GPIO 5 ──yellow────────────▶ MAX98357A LRC
    GPIO 6 ──green─────────────▶ MAX98357A DIN

    MAX98357A Speaker + ───────▶ CQR0508 Speaker +
    MAX98357A Speaker - ───────▶ CQR0508 Speaker -
```

---

## Power

Both devices powered via USB-C (UART port) from wall charger. 5V 1A minimum.

## Shared Power Bus on Breadboard

The MB-102 breadboard has power rails (+ and -) on both sides. Use them:
1. Connect ESP32 3V3 to the + rail
2. Connect ESP32 GND to the - rail
3. All peripheral VCC/VDD connect to + rail
4. All peripheral GND connect to - rail

This keeps wiring clean and avoids daisy-chaining power through components.

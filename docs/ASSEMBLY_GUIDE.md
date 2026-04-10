# Assembly & Setup Guide

Step-by-step from unboxing to working prototype.

---

## Phase 0: Before the Hardware Arrives

### 0.1 Install PlatformIO

1. Install VS Code if not already: https://code.visualstudio.com/
2. Open VS Code → Extensions (Ctrl+Shift+X) → Search "PlatformIO IDE" → Install
3. Restart VS Code. PlatformIO home page should appear.
4. PlatformIO will auto-install its core and tools on first run.

### 0.2 Create HiveMQ Cloud Account (Free)

1. Go to https://console.hivemq.cloud/
2. Sign up (GitHub or email)
3. Create a **free Serverless cluster**
4. Pick region closest to you (EU)
5. Once created, note the **Cluster URL** (looks like `abc123.s1.eu.hivemq.cloud`)
6. Go to **Access Management** → Create credentials:
   - Username: `voicealert`
   - Password: pick a strong one
   - Permissions: Publish and Subscribe
7. Save these — you'll put them in `config.h` later:
   ```
   Broker URL: __________.s1.eu.hivemq.cloud
   Username:   __________
   Password:   __________
   ```

### 0.3 Set Up ntfy on Your Phone

1. Install **ntfy** app:
   - Android: [Play Store](https://play.google.com/store/apps/details?id=io.heckel.ntfy)
   - iOS: [App Store](https://apps.apple.com/app/ntfy/id1625396347)
2. Open app → tap **+** → Subscribe to topic
3. Enter a unique topic name, e.g.: `voicealert-oma-geheim4729`
   - Make it unguessable. Anyone who knows the topic name can send to it.
   - No account needed.
4. **Android**: Go to ntfy settings → topic settings → set to "Max priority" and enable "Instant delivery". This ensures the notification bypasses battery optimization and DND.
5. Test it from terminal:
   ```bash
   curl -d "Test message" https://ntfy.sh/voicealert-oma-geheim4729
   ```
   Your phone should buzz immediately.

---

## Phase 1: Parts Inventory

When everything arrives, check:

```
□ 2x ESP32-S3-DevKitC-1-N16R8
     Check: two USB-C ports, "ESP32-S3" printed on the metal shield
     
□ 1x ICS-43434 I2S Microphone breakout
     Check: tiny board with small hole (mic), 6 pin holes
     
□ 1x MAX98357A I2S amplifier breakout
     Check: small board, 7+ pin holes, screw terminal or pads for speaker
     
□ 1x CQRobot CQR0508 Speaker
     Check: enclosed box with JST connector wire
     
□ 1x 3.3V Active Buzzer module
     Check: small PCB with 3 pins (S/VCC/GND or +/-/S), black cylinder on top
     
□ 2x MB-102 Breadboard (830 points)
     Check: two power rails (red+blue lines) on each side
     
□ Dupont jumper wire kit
     Check: mix of M-M, M-F, F-F wires in various colors
     
□ 2x USB-C cables
     Check: data cables, not charge-only (charge-only won't flash firmware)
     
□ Pin headers (usually included with breakout boards)
     Check: straight pin strips. If not included, order separately.
```

---

## Phase 2: Soldering Prep Work

> See [SOLDERING_GUIDE.md](SOLDERING_GUIDE.md) for detailed technique.

### 2.1 Solder Pin Headers onto ICS-43434

1. Break off a strip of **6 pins** from the pin header row
2. Insert the **short side** of pins through the ICS-43434 board holes, from the **top** (component side). Long pins stick out the bottom.
3. The long side is what plugs into the breadboard later.
4. Flip the board upside down (component side down). The short pin ends and pads face up.
5. Solder each of the 6 pins to their pads. See SOLDERING_GUIDE.md section 4.
6. Inspect: 6 shiny cone-shaped joints, no bridges between adjacent pads.

### 2.2 Solder Pin Headers onto MAX98357A

Same process as above:
1. Break off a strip of **7 pins** (check your board — count the holes)
2. Insert short side from top, long side sticks out bottom
3. Flip and solder all pins
4. Inspect joints

### 2.3 Speaker Connection

Check your MAX98357A board:
- **If it has screw terminals for speaker**: Just strip the CQR0508 wires (or cut the JST plug) and screw them in. No soldering.
- **If it has bare pads for speaker**: Solder the speaker wires to the + and - pads. See SOLDERING_GUIDE.md section 5.

---

## Phase 3: Breadboard Assembly — Sender

### 3.1 Place ESP32 on Breadboard

1. The ESP32-S3-DevKitC-1 is wide. Place it straddling the **center gap** of the MB-102 breadboard.
2. Push the pin headers firmly into the breadboard.
3. The USB-C ports should face the edge of the breadboard for easy cable access.
4. If the board is too wide for the center gap: offset it to one side, only insert one row of pins. Use F-M dupont wires for the other side.

### 3.2 Wire the Power Bus

1. **Red wire**: ESP32 3V3 pin → breadboard + rail (red line)
2. **Black wire**: ESP32 GND pin → breadboard - rail (blue line)
3. Now any component can tap power from the rails instead of crowding the ESP32 pins.

### 3.3 Wire ICS-43434 Microphone

Place the ICS-43434 breakout on the breadboard (away from ESP32, same breadboard).

| From | To | Wire Color |
|------|----|-----------|
| ESP32 GPIO 4 | ICS-43434 SCK | Orange |
| ESP32 GPIO 5 | ICS-43434 WS | Yellow |
| ESP32 GPIO 6 | ICS-43434 SD | Green |
| Breadboard + rail | ICS-43434 VDD | Red |
| Breadboard - rail | ICS-43434 GND | Black |
| Breadboard - rail | ICS-43434 L/R | Black |

### 3.4 Wire Active Buzzer

Plug the buzzer module into the breadboard, or use F-M dupont wires.

| From | To | Wire Color |
|------|----|-----------|
| ESP32 GPIO 7 | Buzzer S (Signal) | White |
| Breadboard + rail | Buzzer VCC (+) | Red |
| Breadboard - rail | Buzzer GND (-) | Black |

### 3.5 Verify Sender Wiring

Before powering on, double-check:
- [ ] No wires touching each other where they shouldn't
- [ ] 3V3 is NOT connected to GND (short circuit = dead board)
- [ ] GND connections are solid (loose GND = erratic behavior)
- [ ] Mic L/R pin is connected to GND (not floating)
- [ ] Buzzer signal goes to GPIO 7, not VCC

---

## Phase 4: Breadboard Assembly — Receiver

### 4.1 Place ESP32 on Second Breadboard

Same as sender: straddle center gap, USB-C ports at the edge.

### 4.2 Wire the Power Bus

1. **Red wire**: ESP32 5V pin → breadboard + rail
   (Using 5V instead of 3V3 for the amp — louder)
2. **Black wire**: ESP32 GND pin → breadboard - rail

> We also need 3V3 for the amp's SD (enable) pin. Run a separate wire from ESP32 3V3 to the MAX98357A SD pin directly.

### 4.3 Wire MAX98357A Amplifier

Place MAX98357A on the breadboard.

| From | To | Wire Color |
|------|----|-----------|
| ESP32 GPIO 4 | MAX98357A BCLK | Orange |
| ESP32 GPIO 5 | MAX98357A LRC | Yellow |
| ESP32 GPIO 6 | MAX98357A DIN | Green |
| Breadboard + rail (5V) | MAX98357A VIN | Red |
| Breadboard - rail | MAX98357A GND | Black |
| ESP32 3V3 | MAX98357A SD | Blue |
| (leave unconnected) | MAX98357A GAIN | — |

### 4.4 Connect Speaker

- If screw terminal: strip wires, screw in
- If JST: plug in (if compatible) or solder adapter
- Polarity: + to +, - to -

### 4.5 Verify Receiver Wiring

Before powering on:
- [ ] 5V goes to MAX98357A VIN, NOT to any other component's VCC
- [ ] 3V3 goes to MAX98357A SD pin (enable)
- [ ] GAIN pin is floating (not connected to anything)
- [ ] Speaker polarity correct (+ to +)
- [ ] No shorts between power rails

---

## Phase 5: Firmware — Configure and Flash

### 5.1 Open Project in PlatformIO

1. Open VS Code
2. File → Open Folder → navigate to `VoiceAlert/sender/`
3. PlatformIO should detect `platformio.ini` and set up the project
4. Wait for PlatformIO to download the ESP32-S3 platform and libraries (first time takes a few minutes)

### 5.2 Edit Sender Config

Open `sender/include/config.h` and fill in:

```cpp
#define WIFI_SSID     "YourWiFiName"
#define WIFI_PASS     "YourWiFiPassword"

#define MQTT_BROKER   "abc123.s1.eu.hivemq.cloud"  // From HiveMQ dashboard
#define MQTT_USER     "voicealert"                   // From HiveMQ Access Management
#define MQTT_PASS     "YourMQTTPassword"

#define NTFY_TOPIC    "voicealert-oma-geheim4729"    // Same as phone subscription

#define DEVICE_NAME   "wohnzimmer"                   // Or whatever room
```

### 5.3 Flash Sender

1. Connect ESP32 (sender) via USB-C **UART port** (the one labeled "USB" or "UART", NOT "OTG")
2. In VS Code bottom toolbar, click the **→ arrow** (Upload) or press `Ctrl+Alt+U`
3. If it fails to find the port:
   - On WSL: USB passthrough may be needed. Use `usbipd` on Windows to attach the device to WSL. OR flash directly from Windows using PlatformIO on Windows.
   - On native Linux: check `ls /dev/ttyUSB*` or `/dev/ttyACM*`
4. Upload should show progress bar. When done: `SUCCESS`
5. Click the **plug icon** (Serial Monitor) or `Ctrl+Alt+S` to open serial monitor
6. You should see:
   ```
   =============================
     VoiceAlert Sender v0.1
     Device: wohnzimmer
   =============================
   
   Connecting to WiFi 'YourWiFiName'....
   WiFi connected. IP: 192.168.x.x
   Connecting to MQTT broker...
   MQTT connected.
   Ready. Press BOOT button to trigger alert.
   ```

### 5.4 Edit Receiver Config

1. Open `VoiceAlert/receiver/` in VS Code
2. Edit `receiver/include/config.h` — same MQTT credentials as sender
3. WiFi credentials should be YOUR home network (receiver is at your house)

### 5.5 Flash Receiver

Same process as sender but with the second ESP32.

### 5.6 WSL Note

**If using WSL2**: USB serial devices don't pass through to WSL by default. Two options:

**Option A (Recommended)**: Install PlatformIO on Windows natively, flash from there.
1. Install VS Code + PlatformIO on Windows
2. Open the project from Windows path: `\\wsl$\Ubuntu\home\ungj\VoiceAlert\sender\`

**Option B**: Use usbipd-win to pass USB through to WSL
```powershell
# In Windows PowerShell (admin):
winget install usbipd
usbipd list                    # Find the ESP32 bus ID
usbipd bind --busid X-X       # Bind it
usbipd attach --wsl --busid X-X  # Attach to WSL
```
Then in WSL: `ls /dev/ttyACM*` should show the device.

---

## Phase 6: End-to-End Test

### 6.1 Test Setup

1. Sender ESP32 powered and showing "Ready" in serial monitor
2. Receiver ESP32 powered and showing "Waiting for alerts" in serial monitor
3. ntfy app open on phone, subscribed to your topic

### 6.2 Test Sequence

1. **Press the BOOT button on the sender ESP32**
2. Sender should:
   - Beep twice (confirmation)
   - Print "ALERT TRIGGERED" in serial monitor
   - Print MQTT publish confirmation
   - Print ntfy send confirmation
   - LED goes red briefly, then back to green
3. Receiver should (within ~1 second):
   - Print "ALARM TRIGGERED BY SENDER"
   - Start playing siren through speaker
   - LED flashes red
4. Phone should:
   - Buzz with ntfy notification
   - Title: "NOTFALL - Hilfe benoetigt"
5. **Press BOOT button on receiver** to silence the alarm
6. Try pressing sender BOOT again within 30 seconds — should say "Cooldown active"
7. Wait 30 seconds, press again — full alert cycle repeats

### 6.3 Troubleshooting

| Symptom | Check |
|---------|-------|
| "WiFi connection FAILED" | SSID/password correct? ESP32 within WiFi range? 2.4GHz network? (ESP32 doesn't support 5GHz) |
| "MQTT failed (rc=-2)" | Broker URL correct? Internet working? Check HiveMQ dashboard — is cluster running? |
| "MQTT failed (rc=5)" | Wrong MQTT username/password. Check HiveMQ Access Management. |
| No sound from speaker | SD pin connected to 3V3? Speaker wired to correct pads? Check GPIO pin numbers match config. |
| Buzzer doesn't beep | Signal pin on GPIO 7? VCC connected to 3V3 (not 5V)? Is it an ACTIVE buzzer (not passive)? |
| ntfy notification not received | Topic name matches exactly? Phone connected to internet? ntfy app battery optimization disabled? |
| Serial monitor shows garbage | Baud rate set to 115200 in serial monitor settings? |
| Upload fails | Correct USB-C port (UART, not OTG)? Hold BOOT button while clicking upload? Try different USB cable. |

---

## Phase 7: Next Steps (After Prototype Works)

1. **Phase 2 — Wake Word**: Integrate Picovoice Porcupine for voice trigger
2. **Phase 3 — Hardening**: Heartbeat monitoring, OTA updates, reconnection logic
3. **Phase 4 — Multi-Room**: Flash additional senders with different `DEVICE_NAME`
4. **Enclosure**: 3D print or buy a small project box
5. **Battery backup**: Add LiPo + charging circuit for power outage resilience

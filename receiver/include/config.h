#ifndef CONFIG_H
#define CONFIG_H

// ── WiFi ─────────────────────────────────────────────
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"

// ── MQTT (HiveMQ Cloud) ─────────────────────────────
// Must match sender config
#define MQTT_BROKER "YOUR_CLUSTER.s1.eu.hivemq.cloud"
#define MQTT_PORT 8883
#define MQTT_USER "YOUR_MQTT_USER"
#define MQTT_PASS "YOUR_MQTT_PASS"
#define MQTT_TOPIC "voicealert/alert"
#define MQTT_CLIENT "voicealert-receiver-01"

// ── Pins ─────────────────────────────────────────────
// I2S output to MAX98357A
#define I2S_BCLK_PIN 4  // Bit clock
#define I2S_LRCLK_PIN 5 // Word select (LRC)
#define I2S_DOUT_PIN 6  // Data out (DIN on amp)

#define ACK_BUTTON_PIN 0 // BOOT button to silence alarm
#define RGB_LED_PIN 48   // Onboard WS2812 RGB LED

// ── Audio ────────────────────────────────────────────
#define SAMPLE_RATE 44100
#define SIREN_LOW_HZ 800.0f
#define SIREN_HIGH_HZ 1200.0f
#define SIREN_TONE_MS 500   // Each tone duration
#define ALARM_DURATION_S 60 // Max alarm duration before auto-silence

#endif

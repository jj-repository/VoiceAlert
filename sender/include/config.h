#ifndef CONFIG_H
#define CONFIG_H

// ── WiFi ─────────────────────────────────────────────
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"

// ── MQTT (HiveMQ Cloud) ─────────────────────────────
// Create free account: https://console.hivemq.cloud/
// After creating a cluster, create credentials under "Access Management"
#define MQTT_BROKER "YOUR_CLUSTER.s1.eu.hivemq.cloud"
#define MQTT_PORT 8883
#define MQTT_USER "YOUR_MQTT_USER"
#define MQTT_PASS "YOUR_MQTT_PASS"
#define MQTT_TOPIC "voicealert/alert"
#define MQTT_CLIENT "voicealert-sender-01"

// ── ntfy.sh ──────────────────────────────────────────
// Pick a unique, unguessable topic name
// Install ntfy app on phone, subscribe to same topic
#define NTFY_TOPIC "voicealert-CHANGE-THIS-TO-SOMETHING-UNIQUE"

// ── Device Identity ──────────────────────────────────
#define DEVICE_NAME "wohnzimmer"

// ── Pins ─────────────────────────────────────────────
#define BUZZER_PIN 7   // Active buzzer signal pin
#define TRIGGER_PIN 0  // BOOT button (built-in, active LOW)
#define RGB_LED_PIN 48 // Onboard WS2812 RGB LED

// ── Timing ───────────────────────────────────────────
#define ALERT_COOLDOWN_MS 30000 // 30s between alerts
#define DEBOUNCE_MS 200         // Button debounce

#endif

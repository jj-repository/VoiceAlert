#include "config.h"
#include <Arduino.h>
#include <HTTPClient.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>

// ── State ────────────────────────────────────────────
WiFiClientSecure tlsClient;
PubSubClient mqtt(tlsClient);
unsigned long lastAlertTime = 0;
bool mqttConnected = false;

// ── LED ──────────────────────────────────────────────
void setLED(uint8_t r, uint8_t g, uint8_t b) {
  neopixelWrite(RGB_LED_PIN, r, g, b);
}

// ── WiFi ─────────────────────────────────────────────
void connectWiFi() {
  Serial.printf("Connecting to WiFi '%s'", WIFI_SSID);
  setLED(0, 0, 30); // Blue: connecting

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("\nWiFi connected. IP: %s\n",
                  WiFi.localIP().toString().c_str());
    setLED(0, 30, 0); // Green: connected
  } else {
    Serial.println("\nWiFi connection FAILED. Restarting in 5s...");
    setLED(30, 0, 0); // Red: error
    delay(5000);
    ESP.restart();
  }
}

// ── MQTT ─────────────────────────────────────────────
void connectMQTT() {
  // Skip cert verification for prototype. For production, pin the root CA.
  tlsClient.setInsecure();

  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  mqtt.setKeepAlive(60);

  Serial.printf("Connecting to MQTT broker '%s'...\n", MQTT_BROKER);
  int attempts = 0;
  while (!mqtt.connected() && attempts < 5) {
    if (mqtt.connect(MQTT_CLIENT, MQTT_USER, MQTT_PASS)) {
      Serial.println("MQTT connected.");
      mqttConnected = true;
      setLED(0, 30, 0); // Green: all good
      return;
    }
    Serial.printf("MQTT failed (rc=%d), retry %d/5...\n", mqtt.state(),
                  attempts + 1);
    attempts++;
    delay(2000);
  }
  Serial.println("MQTT connection failed. ntfy will still work.");
  mqttConnected = false;
  setLED(30, 30, 0); // Yellow: partial (no MQTT)
}

void ensureMQTT() {
  if (!mqtt.connected()) {
    mqttConnected = false;
    Serial.println("MQTT disconnected. Reconnecting...");
    connectMQTT();
  }
}

// ── Buzzer ───────────────────────────────────────────
void beep(int count, int onMs, int offMs) {
  for (int i = 0; i < count; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(onMs);
    digitalWrite(BUZZER_PIN, LOW);
    if (i < count - 1)
      delay(offMs);
  }
}

void confirmBeep() {
  beep(2, 100, 100); // Two short beeps
}

void errorBeep() {
  beep(3, 50, 50); // Three rapid beeps
}

// ── ntfy.sh ──────────────────────────────────────────
bool sendNtfy() {
  if (WiFi.status() != WL_CONNECTED)
    return false;

  HTTPClient http;
  String url = "https://ntfy.sh/" + String(NTFY_TOPIC);

  http.begin(url);
  http.addHeader("Title", "NOTFALL - Hilfe benoetigt");
  http.addHeader("Priority", "urgent");
  http.addHeader("Tags", "rotating_light");

  String body = String(DEVICE_NAME) + " hat Alarm ausgeloest";
  int code = http.POST(body);
  http.end();

  if (code == 200) {
    Serial.println("ntfy: sent OK");
    return true;
  } else {
    Serial.printf("ntfy: failed (HTTP %d)\n", code);
    return false;
  }
}

// ── MQTT Publish ─────────────────────────────────────
bool publishAlert() {
  if (!mqtt.connected())
    return false;

  char payload[128];
  snprintf(payload, sizeof(payload), "{\"device\":\"%s\",\"time\":%lu}",
           DEVICE_NAME, (unsigned long)(millis() / 1000));

  bool ok = mqtt.publish(MQTT_TOPIC, payload, false);
  if (ok) {
    Serial.printf("MQTT: published to %s\n", MQTT_TOPIC);
  } else {
    Serial.println("MQTT: publish failed");
  }
  return ok;
}

// ── Trigger Check ────────────────────────────────────
// Phase 1: BOOT button. Phase 2: replaced by Porcupine wake word.
bool checkTrigger() {
  static unsigned long lastPress = 0;
  if (digitalRead(TRIGGER_PIN) == LOW && millis() - lastPress > DEBOUNCE_MS) {
    delay(50); // Debounce settle
    if (digitalRead(TRIGGER_PIN) == LOW) {
      lastPress = millis();
      return true;
    }
  }
  return false;
}

// ── Alert Sequence ───────────────────────────────────
void triggerAlert() {
  Serial.println("=== ALERT TRIGGERED ===");
  setLED(30, 0, 0); // Red: alerting

  // Confirmation beep
  confirmBeep();

  // Send via both channels
  bool mqttOk = publishAlert();
  bool ntfyOk = sendNtfy();

  if (mqttOk || ntfyOk) {
    Serial.println("Alert delivered.");
    setLED(0, 30, 0); // Green: success
  } else {
    Serial.println("Alert delivery FAILED on all channels!");
    errorBeep();
    setLED(30, 0, 0); // Red: failure
  }

  Serial.printf("Cooldown: %d seconds\n", ALERT_COOLDOWN_MS / 1000);
}

// ── Setup ────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(1000); // Let serial settle

  Serial.println("\n=============================");
  Serial.println("  VoiceAlert Sender v0.1");
  Serial.printf("  Device: %s\n", DEVICE_NAME);
  Serial.println("=============================\n");

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  pinMode(TRIGGER_PIN, INPUT_PULLUP);

  connectWiFi();
  connectMQTT();

  // Startup beep
  beep(1, 200, 0);
  Serial.println("Ready. Press BOOT button to trigger alert.\n");
}

// ── Loop ─────────────────────────────────────────────
void loop() {
  // Keep MQTT alive
  if (mqtt.connected()) {
    mqtt.loop();
  }

  // Reconnect MQTT every 30 seconds if disconnected
  static unsigned long lastMqttCheck = 0;
  if (!mqtt.connected() && millis() - lastMqttCheck > 30000) {
    ensureMQTT();
    lastMqttCheck = millis();
  }

  // Check trigger
  if (checkTrigger()) {
    if (millis() - lastAlertTime >= ALERT_COOLDOWN_MS) {
      triggerAlert();
      lastAlertTime = millis();
    } else {
      unsigned long remaining =
          (ALERT_COOLDOWN_MS - (millis() - lastAlertTime)) / 1000;
      Serial.printf("Cooldown active. %lu seconds remaining.\n", remaining);
      beep(1, 50, 0); // Short beep to acknowledge press
    }
  }
}

#include "config.h"
#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <driver/i2s.h>
#include <math.h>

// ── State ────────────────────────────────────────────
WiFiClientSecure tlsClient;
PubSubClient mqtt(tlsClient);
volatile bool alarmActive = false;
String alarmSource = "";

// ── LED ──────────────────────────────────────────────
void setLED(uint8_t r, uint8_t g, uint8_t b) {
  neopixelWrite(RGB_LED_PIN, r, g, b);
}

// ── I2S Setup (output to MAX98357A) ──────────────────
void setupI2S() {
  i2s_config_t i2s_config = {};
  i2s_config.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX);
  i2s_config.sample_rate = SAMPLE_RATE;
  i2s_config.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
  i2s_config.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT;
  i2s_config.communication_format = I2S_COMM_FORMAT_STAND_I2S;
  i2s_config.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;
  i2s_config.dma_buf_count = 8;
  i2s_config.dma_buf_len = 256;
  i2s_config.use_apll = false;
  i2s_config.tx_desc_auto_clear = true;

  i2s_pin_config_t pin_config = {};
  pin_config.bck_io_num = I2S_BCLK_PIN;
  pin_config.ws_io_num = I2S_LRCLK_PIN;
  pin_config.data_out_num = I2S_DOUT_PIN;
  pin_config.data_in_num = I2S_PIN_NO_CHANGE;

  esp_err_t err = i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  if (err != ESP_OK) {
    Serial.printf("I2S driver install failed: %d\n", err);
    return;
  }

  err = i2s_set_pin(I2S_NUM_0, &pin_config);
  if (err != ESP_OK) {
    Serial.printf("I2S set pin failed: %d\n", err);
    return;
  }

  i2s_zero_dma_buffer(I2S_NUM_0);
  Serial.println("I2S initialized.");
}

// ── Tone Generation ──────────────────────────────────
#define TONE_BUF_SIZE 512

void playTone(float frequency, int durationMs) {
  int totalSamples = SAMPLE_RATE * durationMs / 1000;
  int16_t buffer[TONE_BUF_SIZE];
  size_t bytesWritten;
  int sampleIdx = 0;

  while (sampleIdx < totalSamples) {
    int chunk = min(TONE_BUF_SIZE, totalSamples - sampleIdx);
    for (int i = 0; i < chunk; i++) {
      float t = (float)(sampleIdx + i) / SAMPLE_RATE;
      buffer[i] = (int16_t)(sinf(2.0f * M_PI * frequency * t) * 29000);
    }
    i2s_write(I2S_NUM_0, buffer, chunk * sizeof(int16_t), &bytesWritten,
              portMAX_DELAY);
    sampleIdx += chunk;
  }
}

void silenceI2S() { i2s_zero_dma_buffer(I2S_NUM_0); }

// ── Acknowledge Check ────────────────────────────────
bool checkAcknowledge() {
  static unsigned long lastPress = 0;
  if (digitalRead(ACK_BUTTON_PIN) == LOW && millis() - lastPress > 300) {
    delay(50);
    if (digitalRead(ACK_BUTTON_PIN) == LOW) {
      lastPress = millis();
      return true;
    }
  }
  return false;
}

// ── Siren ────────────────────────────────────────────
void playSiren() {
  Serial.printf("SIREN ACTIVE (max %ds, press BOOT to silence)\n",
                ALARM_DURATION_S);
  unsigned long startTime = millis();
  bool ledState = false;

  while (millis() - startTime < (unsigned long)ALARM_DURATION_S * 1000) {
    // Alternate LED red/off for visual alert
    ledState = !ledState;
    setLED(ledState ? 50 : 0, 0, 0);

    // Low tone
    playTone(SIREN_LOW_HZ, SIREN_TONE_MS);
    if (checkAcknowledge())
      break;
    mqtt.loop();

    // High tone
    ledState = !ledState;
    setLED(ledState ? 50 : 0, 0, 0);
    playTone(SIREN_HIGH_HZ, SIREN_TONE_MS);
    if (checkAcknowledge())
      break;
    mqtt.loop();
  }

  silenceI2S();
  alarmActive = false;
  setLED(0, 30, 0); // Green: back to ready
  Serial.println("Siren stopped.");
}

// ── WiFi ─────────────────────────────────────────────
void connectWiFi() {
  Serial.printf("Connecting to WiFi '%s'", WIFI_SSID);
  setLED(0, 0, 30);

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
    setLED(0, 30, 0);
  } else {
    Serial.println("\nWiFi connection FAILED. Restarting in 5s...");
    setLED(30, 0, 0);
    delay(5000);
    ESP.restart();
  }
}

// ── MQTT ─────────────────────────────────────────────
void mqttCallback(char *topic, byte *payload, unsigned int length) {
  Serial.printf("MQTT message on '%s': ", topic);

  char msg[256];
  int len = min((unsigned int)255, length);
  memcpy(msg, payload, len);
  msg[len] = '\0';
  Serial.println(msg);

  // Extract device name from payload if present
  alarmSource = String(msg);
  alarmActive = true;

  Serial.println(">>> ALARM TRIGGERED BY SENDER <<<");
}

void connectMQTT() {
  tlsClient.setInsecure(); // Prototype. Pin root CA for production.

  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  mqtt.setCallback(mqttCallback);
  mqtt.setKeepAlive(60);

  Serial.printf("Connecting to MQTT broker '%s'...\n", MQTT_BROKER);
  int attempts = 0;
  while (!mqtt.connected() && attempts < 5) {
    if (mqtt.connect(MQTT_CLIENT, MQTT_USER, MQTT_PASS)) {
      Serial.println("MQTT connected.");
      mqtt.subscribe(MQTT_TOPIC, 1); // QoS 1
      Serial.printf("Subscribed to '%s'\n", MQTT_TOPIC);
      setLED(0, 30, 0);
      return;
    }
    Serial.printf("MQTT failed (rc=%d), retry %d/5...\n", mqtt.state(),
                  attempts + 1);
    attempts++;
    delay(2000);
  }
  Serial.println("MQTT connection failed. Will retry in loop.");
  setLED(30, 30, 0);
}

void ensureMQTT() {
  if (!mqtt.connected()) {
    Serial.println("MQTT disconnected. Reconnecting...");
    connectMQTT();
  }
}

// ── Setup ────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=============================");
  Serial.println("  VoiceAlert Receiver v0.1");
  Serial.println("=============================\n");

  pinMode(ACK_BUTTON_PIN, INPUT_PULLUP);

  setupI2S();
  connectWiFi();
  connectMQTT();

  // Startup: short test tone
  playTone(1000.0f, 200);
  silenceI2S();

  Serial.println("Ready. Waiting for alerts...\n");
}

// ── Loop ─────────────────────────────────────────────
void loop() {
  if (mqtt.connected()) {
    mqtt.loop();
  }

  // Reconnect MQTT every 30 seconds if disconnected
  static unsigned long lastMqttCheck = 0;
  if (!mqtt.connected() && millis() - lastMqttCheck > 30000) {
    ensureMQTT();
    lastMqttCheck = millis();
  }

  // Play alarm when triggered
  if (alarmActive) {
    playSiren();
  }
}

#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <cmath>

// --- Update these three values before uploading ---
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* DASHBOARD_URL = "https://wai-check-dashboard--gugu8888.replit.app/";

// Duinotech XC3800 ADC1 sensor pins (3.3V max input)
constexpr uint8_t PH_PIN = 34;         // Board label: G34
constexpr uint8_t TURBIDITY_PIN = 35;  // Board label: G35
constexpr uint8_t WATER_LVL_PIN = 32;  // Board label: G32

uint16_t readAdcOversampled(uint8_t pin) {
  uint32_t sum = 0;
  for (int i = 0; i < 16; i++) {
    sum += analogRead(pin);
  }
  return static_cast<uint16_t>(sum >> 4);
}

void connectWifi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.print("Connecting to Wi-Fi");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Connected! IP: ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  delay(500);

  // Configure 12-bit ADC resolution (0-4095) and 0-3.3V input range
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  connectWifi();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWifi();
  }

  // Read oversampled raw ADC values
  uint16_t raw_ph = readAdcOversampled(PH_PIN);
  uint16_t raw_turb = readAdcOversampled(TURBIDITY_PIN);
  uint16_t raw_water = readAdcOversampled(WATER_LVL_PIN);

  // Convert raw readings to calibrated sensor values
  float ph_volts = (raw_ph / 4095.0f) * 3.3f;
  float ph_value = 7.0f + ((2.5f - ph_volts) / 0.18f);

  float turb_volts = ((raw_turb / 4095.0f) * 3.3f) * 1.5f;
  float turbidity_ntu = fmaxf(
      0.0f,
      -1120.4f * turb_volts * turb_volts + 5742.3f * turb_volts - 4352.9f
  );

  bool water_detected = raw_water > 1000;

  // Format JSON payload
  char json_payload[128];
  snprintf(
      json_payload,
      sizeof(json_payload),
      "{\"ph\":%.2f,\"turbidity\":%.1f,\"water_detected\":%s}",
      ph_value,
      turbidity_ntu,
      water_detected ? "true" : "false"
  );

  Serial.print("Sending payload: ");
  Serial.println(json_payload);

  // Send HTTPS POST request to dashboard
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  if (http.begin(client, DASHBOARD_URL)) {
    http.addHeader("Content-Type", "application/json");
    int httpCode = http.POST(reinterpret_cast<uint8_t*>(json_payload), strlen(json_payload));

    if (httpCode > 0) {
      Serial.printf("Dashboard HTTP Status: %d\n", httpCode);
    } else {
      Serial.printf("HTTP Send failed: %s\n", http.errorToString(httpCode).c_str());
    }
    http.end();
  } else {
    Serial.println("HTTP Request init failed");
  }

  delay(10000);
}

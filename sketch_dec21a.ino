/*
 * ESP32-WROOM + DHT12 (single-bus mode, GPIO 4) -> MQTT
 *
 * Libraries (Arduino Library Manager):
 *   DHT sensor library (Adafruit), Adafruit Unified Sensor,
 *   PubSubClient (Nick O'Leary), ArduinoJson 7.x
 *
 * Wiring: VDD->3V3, GND->GND, SDA->GPIO4 (4.7k-10k pull-up to 3V3),
 *         SCL->GND (selects single-bus mode at power-up)
 */
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include <time.h>


// ---- Edit these ----
const char* WIFI_SSID     = Antonio_NTFiber;
const char* WIFI_PASSWORD = "*****";
const char* MQTT_HOST     = "192.168.100.3";
const uint16_t MQTT_PORT  = 1883;
const char* MQTT_USER     = "";   
const char* MQTT_PASS     = "";
// --------------------

const char* SENSOR_ID  = "sensor_01";
const char* ZONE       = "Zone_A";
const char* MQTT_TOPIC = "factory/zone_a/sensor_01";

constexpr uint8_t  DHT_PIN          = 4;
constexpr uint32_t READ_INTERVAL_MS = 1000;
constexpr uint32_t WIFI_RETRY_MS    = 10000;
constexpr uint32_t MQTT_RETRY_MS    = 5000;
constexpr time_t   MIN_VALID_EPOCH  = 1700000000;  // anything earlier = not synced

DHT dht(DHT_PIN, DHT12);
WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

uint32_t lastRead = 0;
uint32_t lastWifiAttempt = 0;
uint32_t lastMqttAttempt = 0;
bool ntpStarted = false;

void startWiFi() {
  Serial.printf("[WiFi] Connecting to %s\n", WIFI_SSID);
  WiFi.disconnect();
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  lastWifiAttempt = millis();
}

void maintainWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    if (!ntpStarted) {
      Serial.print("[WiFi] Connected, IP ");
      Serial.println(WiFi.localIP());
      configTime(0, 0, "pool.ntp.org");  
      ntpStarted = true;
    }
    return;
  }
  if (millis() - lastWifiAttempt >= WIFI_RETRY_MS) startWiFi();
}

void maintainMQTT() {
  if (WiFi.status() != WL_CONNECTED || mqtt.connected()) return;
  if (lastMqttAttempt != 0 && millis() - lastMqttAttempt < MQTT_RETRY_MS) return;

  String clientId = String(SENSOR_ID) + "-" + String((uint32_t)ESP.getEfuseMac(), HEX);
  Serial.print("[MQTT] Connecting... ");

  bool ok = strlen(MQTT_USER)
              ? mqtt.connect(clientId.c_str(), MQTT_USER, MQTT_PASS)
              : mqtt.connect(clientId.c_str());

  if (ok) Serial.println("connected");
  else    Serial.printf("failed, state=%d\n", mqtt.state());

  lastMqttAttempt = millis();
}

bool utcTimestamp(char* out, size_t len) {
  time_t now = time(nullptr);
  if (now < MIN_VALID_EPOCH) return false;
  struct tm utc;
  gmtime_r(&now, &utc);
  strftime(out, len, "%Y-%m-%dT%H:%M:%SZ", &utc);
  return true;
}

void readAndPublish() {
  float temperature = dht.readTemperature();  // Celsius
  if (isnan(temperature)) {
    Serial.println("[Sensor] Read failed, check wiring");
    return;
  }

  char timestamp[25];
  if (!utcTimestamp(timestamp, sizeof(timestamp))) {
    Serial.printf("[Sensor] %.1f C (waiting for NTP, not published)\n", temperature);
    return;
  }

  JsonDocument doc;
  doc["sensor_id"]   = SENSOR_ID;
  doc["zone"]        = ZONE;
  doc["temperature"] = serialized(String(temperature, 1));
  doc["timestamp"]   = timestamp;

  char payload[192];
  serializeJson(doc, payload, sizeof(payload));

  bool sent = mqtt.connected() && mqtt.publish(MQTT_TOPIC, payload);
  Serial.printf("%s %s\n", sent ? "[Published]" : "[Not sent]", payload);
}

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setSocketTimeout(2);  
  startWiFi();
}

void loop() {
  maintainWiFi();
  maintainMQTT();
  mqtt.loop();

  if (millis() - lastRead >= READ_INTERVAL_MS) {
    lastRead = millis();
    readAndPublish();
  }
}
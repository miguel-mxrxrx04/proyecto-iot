/*
 * Fase 02 (Reto 2): Prototipo intermedio de telemetria JSON + SNTP ISO 8601 + MQTT.
 * Nota: Para operacion en campo sin bloqueos de red ni perdida en microcortes,
 * emplear codigo/06_firmware_final_integrado/nodo_vigilancia_forestal_final.ino.
 */

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

#if __has_include("../06_firmware_final_integrado/secrets.h")
  #include "../06_firmware_final_integrado/secrets.h"
#else
  #include "../06_firmware_final_integrado/secrets.example.h"
#endif

const char*    WIFI_SSID     = SECRET_WIFI_SSID;
const char*    WIFI_PASSWORD = SECRET_WIFI_PASSWORD;
const char*    MQTT_HOST     = SECRET_MQTT_HOST;
const uint16_t MQTT_PORT     = SECRET_MQTT_PORT;
const char*    GROUP_NAME    = SECRET_GROUP_NAME;

constexpr float LATITUDE  = 40.416775f;
constexpr float LONGITUDE = -3.703790f;

const String TOPIC_TELEMETRY = String("iot/") + GROUP_NAME + "/pfa/telemetry";
const String TOPIC_TEST      = String("iot/") + GROUP_NAME + "/pfa/test";

WiFiClient   wifiClient;
PubSubClient mqttClient(wifiClient);

constexpr uint8_t BME680_I2C_ADDR = 0x76;
rgb_lcd      lcd;
Seeed_BME680 bme680(BME680_I2C_ADDR);
Si115X       si1151;

constexpr unsigned long REFRESH_PERIOD = 2000;
unsigned long lastRefresh = 0;

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  Serial.println("[WIFI] IP: " + WiFi.localIP().toString());
}

void iniciarSNTP() {
  configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "hora.roa.es", "minuto.roa.es");
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    delay(500);
  }
}

String getIsoTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return "1970-01-01 00:00:00+00";
  char buf[25];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S%z", &timeinfo);
  buf[22] = '\0';
  return String(buf);
}

void mqttCallback(char* topic, uint8_t* payload, unsigned int length) {
  Serial.print("[MQTT RX] ");
  Serial.println(topic);
  JsonDocument json;
  if (!deserializeJson(json, payload, length)) {
    serializeJson(json, Serial);
    Serial.println();
  }
}

void reconnectMqtt() {
  String clientId = String(GROUP_NAME) + "-" + WiFi.macAddress();
  while (!mqttClient.connected()) {
    if (mqttClient.connect(clientId.c_str())) {
      mqttClient.subscribe(TOPIC_TEST.c_str());
    } else {
      delay(2000);
    }
  }
}

void initMqtt() {
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setBufferSize(512);
  reconnectMqtt();
}

void procesarYEnviarTelemetria() {
  if (bme680.read_sensor_data() != 0) return;

  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0f;

  uint16_t ir  = si1151.ReadIR();
  uint16_t vis = si1151.ReadVisible();

  JsonDocument json;
  json["device_id"]           = GROUP_NAME;
  json["timestamp"]           = getIsoTime();
  json["latitude"]            = LATITUDE;
  json["longitude"]           = LONGITUDE;
  json["temperature"]         = roundf(temp * 10.0f) / 10.0f;
  json["humidity"]            = roundf(hum * 10.0f) / 10.0f;
  json["atmosphericPressure"] = roundf(pres * 10.0f) / 10.0f;
  json["illuminance"]         = vis;
  json["ir"]                  = ir;

  String payload;
  serializeJson(json, payload);
  Serial.println(payload);

  if (!mqttClient.publish(TOPIC_TELEMETRY.c_str(), payload.c_str())) {
    Serial.println("[MQTT WARN] Fallo al publicar telemetria");
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(8, 9);

  lcd.begin(16, 2);
  lcd.setRGB(0, 150, 255);
  lcd.clear();

  bme680.init();
  si1151.Begin();

  initWiFi();
  iniciarSNTP();
  initMqtt();
  lcd.clear();
}

void loop() {
  if (!mqttClient.connected()) {
    reconnectMqtt();
  }
  mqttClient.loop();

  unsigned long now = millis();
  if (now - lastRefresh >= REFRESH_PERIOD) {
    lastRefresh = now;
    procesarYEnviarTelemetria();
  }
}

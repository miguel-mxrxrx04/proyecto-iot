/*
 * Fase 02 (Reto 2): Sincronizacion SNTP (hora.roa.es) y envio de los 9 campos
 * de telemetria JSON hacia iot/grupo_03/pfa/telemetry cada 2 segundos.
 */

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

const char* WIFI_SSID     = "WIFI_SSID";
const char* WIFI_PASSWORD = "WIFI_PASSWORD";

const char* MQTT_HOST     = "mqtt.iot.etsisi.upm.es";
const uint16_t MQTT_PORT  = 1883;
const String GROUP_NAME   = "grupo_03";

const float LATITUDE  = 40.416775;
const float LONGITUDE = -3.703790;

const String TOPIC_TELEMETRY = "iot/" + GROUP_NAME + "/pfa/telemetry";
const String TOPIC_TEST      = "iot/" + GROUP_NAME + "/pfa/test";

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

#define I2C_ADDR uint8_t(0x76)
rgb_lcd lcd;
Seeed_BME680 bme680(I2C_ADDR);
Si115X si1151;

const unsigned long REFRESH_PERIOD = 2000;
unsigned long lastRefresh = 0;

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
  }
  Serial.println("IP address: " + WiFi.localIP().toString());
}

void iniciarSNTP() {
  configTzTime(
    (char*)"CET-1CEST,M3.5.0,M10.5.0/3",
    (char*)"hora.roa.es",
    (char*)"minuto.roa.es"
  );
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    delay(500);
  }
}

String getIsoTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return "1970-01-01 00:00:00+00";
  }
  char buf[25];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S%z", &timeinfo);
  buf[22] = '\0';
  return String(buf);
}

void mqttCallback(char* topic, uint8_t* payload, unsigned int length) {
  Serial.println("Mensaje recibido en: " + String(topic));
  JsonDocument json;
  deserializeJson(json, payload, length);
  serializeJson(json, Serial);
  Serial.println("");
}

void reconnectMqtt() {
  while (!mqttClient.connected()) {
    if (mqttClient.connect(GROUP_NAME.c_str())) {
      mqttClient.subscribe(TOPIC_TEST.c_str());
    } else {
      delay(2000);
    }
  }
}

void initMqtt() {
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  reconnectMqtt();
}

void enviarTelemetria() {
  bme680.read_sensor_data();
  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0;

  uint16_t ir  = si1151.ReadIR();
  uint16_t vis = si1151.ReadVisible();

  JsonDocument json;
  json["device_id"]           = GROUP_NAME;
  json["timestamp"]           = getIsoTime();
  json["latitude"]            = LATITUDE;
  json["longitude"]           = LONGITUDE;
  json["temperature"]         = round(temp * 10.0) / 10.0;
  json["humidity"]            = round(hum * 10.0) / 10.0;
  json["atmosphericPressure"] = round(pres * 10.0) / 10.0;
  json["illuminance"]         = (float)vis;
  json["ir"]                  = (float)ir;

  String payload;
  serializeJson(json, payload);
  Serial.println(payload);

  mqttClient.publish(TOPIC_TELEMETRY.c_str(), payload.c_str());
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
    enviarTelemetria();
  }
}

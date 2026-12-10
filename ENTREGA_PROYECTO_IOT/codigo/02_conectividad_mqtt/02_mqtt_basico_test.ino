/*
 * Fase 02 (Prueba unitaria): Verificacion de enlace Wi-Fi y sesion MQTT
 * sobre el canal iot/grupo_03/pfa/test.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

const char* WIFI_SSID     = "WIFI_SSID";
const char* WIFI_PASSWORD = "WIFI_PASSWORD";

const char* MQTT_HOST     = "mqtt.iot.etsisi.upm.es";
const uint16_t MQTT_PORT  = 1883;
const String GROUP_NAME   = "grupo_03";
const String TOPIC_TEST   = "iot/" + GROUP_NAME + "/pfa/test";

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

const unsigned long REFRESH_PERIOD = 2000;
unsigned long lastRefresh = 0;
unsigned int contador = 0;

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
  }
  Serial.println("IP address: " + WiFi.localIP().toString());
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

void setup() {
  Serial.begin(115200);
  initWiFi();
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  reconnectMqtt();
}

void loop() {
  if (!mqttClient.connected()) {
    reconnectMqtt();
  }
  mqttClient.loop();

  unsigned long now = millis();
  if (now - lastRefresh >= REFRESH_PERIOD) {
    lastRefresh = now;
    JsonDocument json;
    json["device_id"] = GROUP_NAME;
    json["counter"]   = contador++;

    String payload;
    serializeJson(json, payload);
    mqttClient.publish(TOPIC_TEST.c_str(), payload.c_str());
  }
}

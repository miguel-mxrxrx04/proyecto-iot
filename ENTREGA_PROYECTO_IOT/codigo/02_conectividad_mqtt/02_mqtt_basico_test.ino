/**
 * Fase 02 (Prueba unitaria): Conectividad Wi-Fi + PubSubClient + ArduinoJson
 * Extraído del chat del Grupo 03 (22/10/2026) con credenciales anonimizadas.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// --------- Credenciales (sustituir por las del laboratorio) ----------
const char* WIFI_SSID     = "TU_WIFI_SSID";
const char* WIFI_PASSWORD = "TU_WIFI_PASSWORD";

// --------- Broker MQTT ----------
const char*    MQTT_HOST  = "mqtt.iot.etsisi.upm.es";
const uint16_t MQTT_PORT  = 1883;
const char*    GROUP_NAME = "grupo_03";

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

const unsigned long REFRESH_PERIOD = 1000;
unsigned long lastRefresh = 0;
unsigned int contador = 0;

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Conectándose a la red Wi-Fi...");
    delay(1000);
  }
  Serial.println("Wi-Fi conectado. IP: " + WiFi.localIP().toString());
}

void mqttCallback(char* topic, uint8_t* payload, unsigned int length) {
  Serial.println("Mensaje recibido en: " + String(topic));
  JsonDocument json;
  DeserializationError err = deserializeJson(json, payload, length);
  if (!err) {
    serializeJson(json, Serial);
    Serial.println();
  }
}

void initMqtt() {
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setBufferSize(512);

  String clientId = String(GROUP_NAME) + "-test-" + WiFi.macAddress();
  while (!mqttClient.connected()) {
    Serial.println("Conectando al broker MQTT...");
    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("Conectado a " + String(MQTT_HOST));
      mqttClient.subscribe((String("iot/") + GROUP_NAME + "/pfa/test").c_str());
    } else {
      delay(1000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  initWiFi();
  initMqtt();
}

void loop() {
  if (!mqttClient.connected()) {
    initMqtt();
  }
  mqttClient.loop();

  unsigned long now = millis();
  if (now - lastRefresh >= REFRESH_PERIOD) {
    lastRefresh = now;

    JsonDocument json;
    json["sensor"] = "Contador";
    json["value"]  = contador++;

    String payload;
    serializeJson(json, payload);
    mqttClient.publish((String("iot/") + GROUP_NAME + "/pfa/test").c_str(), payload.c_str());
  }
}

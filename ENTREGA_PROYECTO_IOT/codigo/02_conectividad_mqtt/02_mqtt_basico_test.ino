/*
 * Fase 02 (Prueba unitaria): Verificacion de enlace Wi-Fi y sesion MQTT en iot/grupo_03/pfa/test.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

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

WiFiClient   wifiClient;
PubSubClient mqttClient(wifiClient);

constexpr unsigned long REFRESH_PERIOD = 1000;
unsigned long lastRefresh = 0;
unsigned int  contador    = 0;

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
  }
  Serial.println("[WIFI] IP: " + WiFi.localIP().toString());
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

void initMqtt() {
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setBufferSize(512);

  String clientId = String(GROUP_NAME) + "-test-" + WiFi.macAddress();
  while (!mqttClient.connected()) {
    if (mqttClient.connect(clientId.c_str())) {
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

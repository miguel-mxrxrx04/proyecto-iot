/**
 * Fase 02 (Reto 2): Telemetría estandarizada JSON + SNTP ISO 8601 + MQTT
 * Versión base del Grupo 03 (29/10/2026) con credenciales anonimizadas
 * y tamaño de buffer MQTT ampliado a 512 bytes.
 */

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

// --------- Configuración de Red y Proyecto ----------
const char*    WIFI_SSID     = "TU_WIFI_SSID";
const char*    WIFI_PASSWORD = "TU_WIFI_PASSWORD";
const char*    MQTT_HOST     = "mqtt.iot.etsisi.upm.es";
const uint16_t MQTT_PORT     = 1883;
const char*    GROUP_NAME    = "grupo_03";

// Coordenadas del puesto de observación
const float LATITUDE  = 40.416775f;
const float LONGITUDE = -3.703790f;

const String TOPIC_TELEMETRY = String("iot/") + GROUP_NAME + "/pfa/telemetry";
const String TOPIC_TEST      = String("iot/") + GROUP_NAME + "/pfa/test";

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
  Serial.println("Conectándose a Wi-Fi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  Serial.println("Conectado. IP: " + WiFi.localIP().toString());
}

void iniciarSNTP() {
  configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "hora.roa.es", "minuto.roa.es");
  Serial.println("Sincronizando NTP...");
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    delay(500);
  }
  Serial.println("Hora sincronizada.");
}

String getIsoTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) return "1970-01-01 00:00:00+00";
  char buf[25];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S%z", &timeinfo);
  buf[22] = '\0'; // "+0100" -> "+01"
  return String(buf);
}

void mqttCallback(char* topic, uint8_t* payload, unsigned int length) {
  Serial.print("Mensaje en: ");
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
    Serial.println("Conectando a MQTT...");
    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("Conectado a MQTT.");
      mqttClient.subscribe(TOPIC_TEST.c_str());
    } else {
      Serial.printf("Fallo MQTT (rc=%d). Reintento en 2s\n", mqttClient.state());
      delay(2000);
    }
  }
}

void initMqtt() {
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setBufferSize(512); // Necesario para JSON de 9 campos > 256 B
  reconnectMqtt();
}

void procesarYEnviarTelemetria() {
  bme680.read_sensor_data();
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
  json["temperature"]         = round(temp * 10.0f) / 10.0f;
  json["humidity"]            = round(hum * 10.0f) / 10.0f;
  json["atmosphericPressure"] = round(pres * 10.0f) / 10.0f;
  json["illuminance"]         = vis;
  json["ir"]                  = ir;

  String payload;
  serializeJson(json, payload);
  Serial.println(payload);

  bool ok = mqttClient.publish(TOPIC_TELEMETRY.c_str(), payload.c_str());
  if (!ok) {
    Serial.println("[WARN] Error al publicar telemetría MQTT.");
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

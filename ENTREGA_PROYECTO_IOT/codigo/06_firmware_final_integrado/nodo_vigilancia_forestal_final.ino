/**
 * ============================================================================
 * PROYECTO FIN DE ASIGNATURA — VIGILANCIA AMBIENTAL FORESTAL (GRUPO 03)
 * Fase 06: Firmware Final Integrado (ESP32-S3-DevKitC-1-N32R16V)
 * ============================================================================
 * Requisitos cubiertos:
 *   - R1: Adquisición periódica I2C de Grove BME680 (0x76) y Sunlight v2.0 (0x53)
 *   - R2: Interfaz local en Grove LCD RGB 16x2 con semáforo de 3 estados + histéresis
 *   - R3: Diagnóstico completo por consola serie (115200 baudios)
 *   - R4: Conectividad Wi-Fi STA y MQTT no bloqueante con reconexión y LWT
 *   - R5: Telemetría JSON estandarizada con marca temporal ISO 8601 (SNTP ROA)
 *
 * Mejoras de ingeniería integradas frente a los prototipos del chat:
 *   1. Reconexión Wi-Fi y MQTT 100% no bloqueante (el LCD sigue operando offline).
 *   2. Buffer PubSubClient ampliado a 512 bytes (evita fallos silenciosos > 256 B).
 *   3. Client ID único por dirección MAC y mensaje LWT de desconexión abrupta.
 *   4. Umbrales alineados con Total.js FLOW e histéresis para evitar parpadeo.
 *   5. Validación de lecturas I2C (evita publicar ceros o NaN si se suelta un cable).
 * ============================================================================
 */

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <time.h>

#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

// Carga segura de credenciales (crear secrets.h a partir de secrets.h.example)
#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #define SECRET_WIFI_SSID     "TU_WIFI_SSID"
  #define SECRET_WIFI_PASSWORD "TU_WIFI_PASSWORD"
  #define SECRET_MQTT_HOST     "mqtt.iot.etsisi.upm.es"
  #define SECRET_MQTT_PORT     1883
  #define SECRET_GROUP_NAME    "grupo_03"
#endif

// ==================== CONFIGURACIÓN HARDWARE Y RED ====================
constexpr uint8_t  I2C_SDA_PIN        = 8;
constexpr uint8_t  I2C_SCL_PIN        = 9;
constexpr uint8_t  BME680_I2C_ADDR    = 0x76;

const char*    WIFI_SSID     = SECRET_WIFI_SSID;
const char*    WIFI_PASSWORD = SECRET_WIFI_PASSWORD;
const char*    MQTT_HOST     = SECRET_MQTT_HOST;
const uint16_t MQTT_PORT     = SECRET_MQTT_PORT;
const char*    GROUP_NAME    = SECRET_GROUP_NAME;

// Coordenadas del puesto de observación (Madrid)
constexpr float LATITUDE  = 40.416775f;
constexpr float LONGITUDE = -3.703790f;

// Tópicos oficiales (Estandarización común, Memoria PFA pág. 7)
const String TOPIC_TELEMETRY = String("iot/") + GROUP_NAME + "/pfa/telemetry";
const String TOPIC_TEST      = String("iot/") + GROUP_NAME + "/pfa/test";
const String TOPIC_EVENT     = String("iot/") + GROUP_NAME + "/pfa/event";

// Temporizadores no bloqueantes (ms)
constexpr unsigned long TELEMETRY_PERIOD_MS  = 5000;  // Envío cada 5 s (ajustable)
constexpr unsigned long WIFI_RETRY_MS        = 10000; // Reintento Wi-Fi cada 10 s
constexpr unsigned long MQTT_RETRY_MS        = 5000;  // Reintento MQTT cada 5 s

// Histéresis térmica (evita oscilación continua en frontera de umbral)
constexpr float HYST_TEMP_C = 1.0f;

// ==================== OBJETOS GLOBALES ====================
WiFiClient   wifiClient;
PubSubClient mqttClient(wifiClient);

rgb_lcd      lcd;
Seeed_BME680 bme680(BME680_I2C_ADDR);
Si115X       si1151;

enum EstadoNodo : uint8_t { ESTADO_NORMAL = 0, ESTADO_PRECAUCION = 1, ESTADO_ALERTA = 2 };
EstadoNodo estadoActual = ESTADO_NORMAL;

bool bmeOk      = false;
bool sunlightOk = false;
bool sntpInited = false;

unsigned long lastTelemetryMs = 0;
unsigned long lastWifiRetryMs = 0;
unsigned long lastMqttRetryMs = 0;
String        mqttClientId;

// ==================== FUNCIONES AUXILIARES ====================

void iniciarSNTP() {
  if (sntpInited) return;
  configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "hora.roa.es", "minuto.roa.es");
  sntpInited = true;
  Serial.println("[SNTP] Sincronización horaria solicitada a hora.roa.es");
}

String getIsoTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo, 200)) {
    return "1970-01-01 00:00:00+00";
  }
  char buf[25];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S%z", &timeinfo);
  buf[22] = '\0'; // Formato exacto "YYYY-MM-DD HH:MM:SS+01"
  return String(buf);
}

void mqttCallback(char* topic, uint8_t* payload, unsigned int length) {
  Serial.printf("[MQTT RX] Topic: %s | Bytes: %u | Payload: ", topic, length);
  JsonDocument doc;
  if (!deserializeJson(doc, payload, length)) {
    serializeJson(doc, Serial);
  } else {
    for (unsigned int i = 0; i < length; ++i) Serial.write(payload[i]);
  }
  Serial.println();
}

void gestionarConectividadNoBloqueante(unsigned long now) {
  // 1. Mantener enlace Wi-Fi sin bloquear el LCD local
  if (WiFi.status() != WL_CONNECTED) {
    if (now - lastWifiRetryMs >= WIFI_RETRY_MS || lastWifiRetryMs == 0) {
      lastWifiRetryMs = now;
      Serial.println("[WIFI] Intentando conexión a " + String(WIFI_SSID) + "...");
      WiFi.mode(WIFI_STA);
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }
    return;
  }

  // Iniciar SNTP en cuanto haya conexión Wi-Fi
  if (!sntpInited) {
    Serial.println("[WIFI] Conectado. IP: " + WiFi.localIP().toString());
    iniciarSNTP();
  }

  // 2. Mantener sesión MQTT con Client ID único y LWT
  if (!mqttClient.connected()) {
    if (now - lastMqttRetryMs >= MQTT_RETRY_MS || lastMqttRetryMs == 0) {
      lastMqttRetryMs = now;
      const char* lwtPayload = "{\"device_id\":\"grupo_03\",\"state\":\"OFFLINE\",\"reason\":\"LWT_desconexion_abrupta\"}";
      Serial.printf("[MQTT] Conectando a %s:%u como %s...\n", MQTT_HOST, MQTT_PORT, mqttClientId.c_str());
      if (mqttClient.connect(mqttClientId.c_str(), nullptr, nullptr,
                             TOPIC_EVENT.c_str(), 1, false, lwtPayload)) {
        Serial.println("[MQTT] Conectado correctamente.");
        mqttClient.subscribe(TOPIC_TEST.c_str());
      } else {
        Serial.printf("[MQTT] Fallo conexión (rc=%d). Próximo intento en %lu ms\n",
                      mqttClient.state(), MQTT_RETRY_MS);
      }
    }
  } else {
    mqttClient.loop();
  }
}

EstadoNodo evaluarEstadoConHisteresis(float temp, float hum, float pres, uint16_t vis, uint16_t ir,
                                      char* outL1, size_t lenL1, char* outL2, size_t lenL2) {
  // Histéresis para bajar desde ALERTA o PRECAUCION
  float umbralTempRojo  = (estadoActual == ESTADO_ALERTA)     ? (38.0f - HYST_TEMP_C) : 38.0f;
  float umbralTempAmbar = (estadoActual >= ESTADO_PRECAUCION) ? (30.0f - HYST_TEMP_C) : 30.0f;

  // Nivel 2: ALERTA (Rojo) — Alineado con regla_evaluador_estados_flow.js
  if (temp >= 32.0f && hum <= 30.0f) {
    snprintf(outL1, lenL1, "%-16s", "ALERTA INCENDIO");
    snprintf(outL2, lenL2, "T:%.1fC H:%.0f%%    ", temp, hum);
    return ESTADO_ALERTA;
  }
  if (temp > umbralTempRojo || temp < 5.0f) {
    snprintf(outL1, lenL1, "%-16s", "EXTREMO: TEMP");
    snprintf(outL2, lenL2, "%.1f C          ", temp);
    return ESTADO_ALERTA;
  }
  if (hum > 85.0f || hum < 15.0f) {
    snprintf(outL1, lenL1, "%-16s", "EXTREMO: HUMEDAD");
    snprintf(outL2, lenL2, "%.1f %%          ", hum);
    return ESTADO_ALERTA;
  }
  if (pres > 1500.0f || pres < 500.0f) {
    snprintf(outL1, lenL1, "%-16s", "EXTREMO: PRESION");
    snprintf(outL2, lenL2, "%.1f hPa        ", pres);
    return ESTADO_ALERTA;
  }
  if (vis > 2000) {
    snprintf(outL1, lenL1, "%-16s", "EXTREMO: LUZ VIS");
    snprintf(outL2, lenL2, "%u lx           ", vis);
    return ESTADO_ALERTA;
  }
  if (ir > 12500) {
    snprintf(outL1, lenL1, "%-16s", "EXTREMO: LUZ IR");
    snprintf(outL2, lenL2, "%u              ", ir);
    return ESTADO_ALERTA;
  }

  // Nivel 1: PRECAUCION (Amarillo)
  if ((temp >= 28.0f && hum <= 40.0f) || temp > umbralTempAmbar || temp < 10.0f) {
    snprintf(outL1, lenL1, "%-16s", "AVISO: TEMPERAT.");
    snprintf(outL2, lenL2, "T:%.1fC H:%.0f%%    ", temp, hum);
    return ESTADO_PRECAUCION;
  }
  if (hum > 70.0f || hum < 25.0f) {
    snprintf(outL1, lenL1, "%-16s", "AVISO: HUMEDAD");
    snprintf(outL2, lenL2, "%.1f %%          ", hum);
    return ESTADO_PRECAUCION;
  }
  if (pres > 1200.0f || pres < 700.0f) {
    snprintf(outL1, lenL1, "%-16s", "AVISO: PRESION");
    snprintf(outL2, lenL2, "%.1f hPa        ", pres);
    return ESTADO_PRECAUCION;
  }
  if (vis > 1000 || ir > 900) {
    snprintf(outL1, lenL1, "%-16s", "AVISO: RADIACION");
    snprintf(outL2, lenL2, "V:%u IR:%u      ", vis, ir);
    return ESTADO_PRECAUCION;
  }

  // Nivel 0: NORMAL (Verde)
  snprintf(outL1, lenL1, "%-16s", "ESTADO: NORMAL");
  snprintf(outL2, lenL2, "T:%.1fC H:%.0f%%    ", temp, hum);
  return ESTADO_NORMAL;
}

void actualizarLCD(EstadoNodo estado, const char* l1, const char* l2) {
  if (estado == ESTADO_ALERTA)          lcd.setRGB(255, 0, 0);   // Rojo
  else if (estado == ESTADO_PRECAUCION) lcd.setRGB(255, 180, 0); // Amarillo
  else                                  lcd.setRGB(0, 255, 0);   // Verde

  lcd.setCursor(0, 0);
  lcd.print(l1);
  lcd.setCursor(0, 1);
  lcd.print(l2);
}

void procesarYEnviarTelemetria() {
  // Reintento silencioso si el sensor no inicializó al arranque
  if (!bmeOk) bmeOk = bme680.init();
  if (!sunlightOk) sunlightOk = si1151.Begin();

  if (!bmeOk || bme680.read_sensor_data()) {
    Serial.println("[ERROR I2C] Fallo de lectura en Grove BME680.");
    lcd.setRGB(0, 0, 255); // Azul = fallo de sensor
    lcd.setCursor(0, 0); lcd.print("ERROR SENSOR I2C");
    lcd.setCursor(0, 1); lcd.print("Revisar BME680  ");
    return;
  }

  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0f; // hPa
  uint16_t vis = sunlightOk ? si1151.ReadVisible() : 0;
  uint16_t ir  = sunlightOk ? si1151.ReadIR()      : 0;

  if (isnan(temp) || isnan(hum) || isnan(pres) || pres <= 10.0f) {
    Serial.println("[WARN] Lectura inválida descartada (NaN o presión nula).");
    return;
  }

  // 1. Interfaz local LCD RGB (siempre activa, incluso sin Wi-Fi)
  char l1[17], l2[17];
  estadoActual = evaluarEstadoConHisteresis(temp, hum, pres, vis, ir, l1, sizeof(l1), l2, sizeof(l2));
  actualizarLCD(estadoActual, l1, l2);

  // 2. Construcción de JSON conforme al estándar común (Memoria PFA pág. 7)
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

  char payload[384];
  size_t n = serializeJson(json, payload, sizeof(payload));

  // 3. Diagnóstico serie (R3)
  Serial.printf("[TELEMETRIA] (%u B) %s\n", (unsigned)n, payload);

  // 4. Publicación MQTT si hay enlace activo (R4, R5)
  if (mqttClient.connected()) {
    bool ok = mqttClient.publish(TOPIC_TELEMETRY.c_str(), payload);
    if (!ok) {
      Serial.println("[MQTT ERROR] Falló publish() (revisar tamaño de buffer o enlace).");
    }
  } else {
    Serial.println("[OFFLINE] Sin conexión MQTT; lectura mostrada solo en LCD local.");
  }
}

// ==================== SETUP Y LOOP ====================

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("\n=== Nodo Vigilancia Ambiental Forestal (Grupo 03) ===");

  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  lcd.begin(16, 2);
  lcd.setRGB(0, 150, 255);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("VIGILANCIA G-03 ");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando I2C...");

  bmeOk      = bme680.init();
  sunlightOk = si1151.Begin();
  Serial.printf("[I2C] BME680=%s | Sunlight=%s\n", bmeOk ? "OK" : "ERROR", sunlightOk ? "OK" : "ERROR");

  // Client ID único basado en MAC para evitar expulsiones mutuas en el broker
  mqttClientId = String(GROUP_NAME) + "-" + WiFi.macAddress();
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setBufferSize(512); // Indispensable para payloads JSON > 256 bytes

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void loop() {
  unsigned long now = millis();

  gestionarConectividadNoBloqueante(now);

  if (now - lastTelemetryMs >= TELEMETRY_PERIOD_MS || lastTelemetryMs == 0) {
    lastTelemetryMs = now;
    procesarYEnviarTelemetria();
  }
}

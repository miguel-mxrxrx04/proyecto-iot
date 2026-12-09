/*
 * Vigilancia Ambiental Forestal - Grupo 03 (grupo_03)
 * Firmware integrado para ESP32-S3-DevKitC-1-N32R16V
 *
 * Bus I2C (SDA = GPIO 8, SCL = GPIO 9):
 *   - Grove BME680 (0x76)
 *   - Grove Sunlight Sensor v2.0 Si115X (0x53)
 *   - Grove LCD RGB Backlight 16x2 (0x3E texto / 0x62 RGB)
 */

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <math.h>
#include <time.h>

#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #include "secrets.example.h"
#endif

constexpr uint8_t I2C_SDA_PIN     = 8;
constexpr uint8_t I2C_SCL_PIN     = 9;
constexpr uint8_t BME680_I2C_ADDR = 0x76;
constexpr uint8_t SI115X_I2C_ADDR = 0x53;

const char*    WIFI_SSID     = SECRET_WIFI_SSID;
const char*    WIFI_PASSWORD = SECRET_WIFI_PASSWORD;
const char*    MQTT_HOST     = SECRET_MQTT_HOST;
const uint16_t MQTT_PORT     = SECRET_MQTT_PORT;
const char*    GROUP_NAME    = SECRET_GROUP_NAME;

constexpr float LATITUDE  = 40.416775f;
constexpr float LONGITUDE = -3.703790f;

const String TOPIC_TELEMETRY = String("iot/") + GROUP_NAME + "/pfa/telemetry";
const String TOPIC_TEST      = String("iot/") + GROUP_NAME + "/pfa/test";
const String TOPIC_EVENT     = String("iot/") + GROUP_NAME + "/pfa/event";

constexpr unsigned long TELEMETRY_PERIOD_MS = 5000;
constexpr unsigned long WIFI_RETRY_MS       = 10000;
constexpr unsigned long MQTT_RETRY_MS       = 5000;

// Banda muerta descendente identica a regla_evaluador_estados_flow.js
constexpr float HYST_TEMP_C  = 1.5f;
constexpr float HYST_HUM_PCT = 4.0f;

// Cola circular Store-and-Forward en SRAM (~24 KB) para microcortes de red
constexpr size_t MAX_QUEUE         = 64;
constexpr size_t PAYLOAD_MAX_BYTES = 384;
constexpr size_t DRAIN_BATCH_MAX   = 8;

struct TramaOffline {
  char payload[PAYLOAD_MAX_BYTES];
};

TramaOffline colaOffline[MAX_QUEUE];
size_t qHead  = 0;
size_t qTail  = 0;
size_t qCount = 0;

WiFiClient   wifiClient;
PubSubClient mqttClient(wifiClient);

rgb_lcd      lcd;
Seeed_BME680 bme680(BME680_I2C_ADDR);
Si115X       si1151;

enum EstadoNodo : uint8_t {
  ESTADO_NORMAL     = 0,
  ESTADO_PRECAUCION = 1,
  ESTADO_ALERTA     = 2
};

EstadoNodo estadoActual = ESTADO_NORMAL;

bool bmeOk      = false;
bool sunlightOk = false;
bool sntpInited = false;

unsigned long lastTelemetryMs = 0;
unsigned long lastWifiRetryMs = 0;
unsigned long lastMqttRetryMs = 0;
String        mqttClientId;

bool dispositivoI2CPresente(uint8_t addr) {
  Wire.beginTransmission(addr);
  return (Wire.endTransmission() == 0);
}

void encolarOffline(const char* jsonPayload) {
  strncpy(colaOffline[qTail].payload, jsonPayload, PAYLOAD_MAX_BYTES - 1);
  colaOffline[qTail].payload[PAYLOAD_MAX_BYTES - 1] = '\0';
  qTail = (qTail + 1) % MAX_QUEUE;
  if (qCount < MAX_QUEUE) {
    qCount++;
  } else {
    // Ante corte prolongado se sobrescribe la muestra mas antigua
    qHead = (qHead + 1) % MAX_QUEUE;
  }
}

void drenarColaOffline() {
  size_t enviados = 0;
  while (qCount > 0 && enviados < DRAIN_BATCH_MAX && mqttClient.connected()) {
    if (mqttClient.publish(TOPIC_TELEMETRY.c_str(), colaOffline[qHead].payload)) {
      qHead = (qHead + 1) % MAX_QUEUE;
      qCount--;
      enviados++;
      mqttClient.loop();
    } else {
      break;
    }
  }
  if (enviados > 0) {
    Serial.printf("[QUEUE] Reenviadas %u tramas (pendientes=%u)\n",
                  (unsigned)enviados, (unsigned)qCount);
  }
}

void iniciarSNTP() {
  if (sntpInited) return;
  configTzTime("CET-1CEST,M3.5.0,M10.5.0/3", "hora.roa.es", "minuto.roa.es");
  sntpInited = true;
  Serial.println("[SNTP] Sincronizacion solicitada a hora.roa.es");
}

bool obtenerMarcaIso8601(char* outBuf, size_t len) {
  struct tm timeinfo;
  // Timeout de 50 ms para no penalizar el refresco local si no hay NTP
  if (!getLocalTime(&timeinfo, 50) || (timeinfo.tm_year + 1900) < 2026) {
    snprintf(outBuf, len, "1970-01-01 00:00:00+00");
    return false;
  }
  strftime(outBuf, len, "%Y-%m-%d %H:%M:%S%z", &timeinfo);
  if (strlen(outBuf) >= 22) {
    outBuf[22] = '\0';
  }
  return true;
}

void mqttCallback(char* topic, uint8_t* payload, unsigned int length) {
  Serial.printf("[MQTT RX] %s (%u B): ", topic, length);
  JsonDocument doc;
  if (!deserializeJson(doc, payload, length)) {
    serializeJson(doc, Serial);
  } else {
    for (unsigned int i = 0; i < length; ++i) Serial.write(payload[i]);
  }
  Serial.println();
}

void gestionarConectividadNoBloqueante(unsigned long now) {
  if (WiFi.status() != WL_CONNECTED) {
    if (now - lastWifiRetryMs >= WIFI_RETRY_MS || lastWifiRetryMs == 0) {
      lastWifiRetryMs = now;
      Serial.printf("[WIFI] Reconectando a %s\n", WIFI_SSID);
      WiFi.disconnect();
      WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    }
    return;
  }

  if (!sntpInited) {
    Serial.printf("[WIFI] Activo. IP=%s\n", WiFi.localIP().toString().c_str());
    iniciarSNTP();
  }

  if (!mqttClient.connected()) {
    if (now - lastMqttRetryMs >= MQTT_RETRY_MS || lastMqttRetryMs == 0) {
      lastMqttRetryMs = now;
      char lwtPayload[128];
      snprintf(lwtPayload, sizeof(lwtPayload),
               "{\"device_id\":\"%s\",\"state\":\"OFFLINE\","
               "\"reason\":\"LWT_desconexion_abrupta\"}",
               GROUP_NAME);

      Serial.printf("[MQTT] Conectando a %s:%u (id=%s)\n",
                    MQTT_HOST, MQTT_PORT, mqttClientId.c_str());
      if (mqttClient.connect(mqttClientId.c_str(), nullptr, nullptr,
                             TOPIC_EVENT.c_str(), 1, false, lwtPayload)) {
        Serial.println("[MQTT] Sesion establecida");
        mqttClient.subscribe(TOPIC_TEST.c_str());
        drenarColaOffline();
      } else {
        Serial.printf("[MQTT] Error rc=%d. Reintento en %lu ms\n",
                      mqttClient.state(), MQTT_RETRY_MS);
      }
    }
  } else {
    mqttClient.loop();
    if (qCount > 0) {
      drenarColaOffline();
    }
  }
}

EstadoNodo evaluarEstadoConHisteresis(float temp, float hum, float pres,
                                      uint16_t vis, uint16_t ir,
                                      char* outL1, size_t lenL1,
                                      char* outL2, size_t lenL2) {
  const bool enAlerta       = (estadoActual == ESTADO_ALERTA);
  const bool enAvisoOAlerta = (estadoActual != ESTADO_NORMAL);

  const float tCombAlerta = enAlerta ? (32.0f - HYST_TEMP_C)  : 32.0f;
  const float hCombAlerta = enAlerta ? (30.0f + HYST_HUM_PCT) : 30.0f;
  const float tMaxAlerta  = enAlerta ? (38.0f - HYST_TEMP_C)  : 38.0f;
  const float tMinAlerta  = enAlerta ? (5.0f  + HYST_TEMP_C)  : 5.0f;
  const float hMaxAlerta  = enAlerta ? (85.0f - HYST_HUM_PCT) : 85.0f;
  const float hMinAlerta  = enAlerta ? (15.0f + HYST_HUM_PCT) : 15.0f;

  if (temp >= tCombAlerta && hum <= hCombAlerta) {
    snprintf(outL1, lenL1, "%-16s", "ALERTA INCENDIO");
    snprintf(outL2, lenL2, "T:%.1fC H:%.0f%%    ", temp, hum);
    return ESTADO_ALERTA;
  }
  if (temp > tMaxAlerta || temp < tMinAlerta) {
    snprintf(outL1, lenL1, "%-16s", "EXTREMO: TEMP");
    snprintf(outL2, lenL2, "%.1f C          ", temp);
    return ESTADO_ALERTA;
  }
  if (hum > hMaxAlerta || hum < hMinAlerta) {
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

  const float tCombPrec = enAvisoOAlerta ? (28.0f - HYST_TEMP_C)  : 28.0f;
  const float hCombPrec = enAvisoOAlerta ? (40.0f + HYST_HUM_PCT) : 40.0f;
  const float tMaxPrec  = enAvisoOAlerta ? (30.0f - HYST_TEMP_C)  : 30.0f;
  const float tMinPrec  = enAvisoOAlerta ? (10.0f + HYST_TEMP_C)  : 10.0f;
  const float hMaxPrec  = enAvisoOAlerta ? (70.0f - HYST_HUM_PCT) : 70.0f;
  const float hMinPrec  = enAvisoOAlerta ? (25.0f + HYST_HUM_PCT) : 25.0f;

  if ((temp >= tCombPrec && hum <= hCombPrec) ||
      temp > tMaxPrec || temp < tMinPrec) {
    snprintf(outL1, lenL1, "%-16s", "AVISO: TEMPERAT.");
    snprintf(outL2, lenL2, "T:%.1fC H:%.0f%%    ", temp, hum);
    return ESTADO_PRECAUCION;
  }
  if (hum > hMaxPrec || hum < hMinPrec) {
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

  snprintf(outL1, lenL1, "%-16s", "ESTADO: NORMAL");
  snprintf(outL2, lenL2, "T:%.1fC H:%.0f%%    ", temp, hum);
  return ESTADO_NORMAL;
}

void actualizarLCD(EstadoNodo estado, const char* l1, const char* l2) {
  if (estado == ESTADO_ALERTA)          lcd.setRGB(255, 0, 0);
  else if (estado == ESTADO_PRECAUCION) lcd.setRGB(255, 180, 0);
  else                                  lcd.setRGB(0, 255, 0);

  lcd.setCursor(0, 0);
  lcd.print(l1);
  lcd.setCursor(0, 1);
  lcd.print(l2);
}

void procesarYEnviarTelemetria() {
  const bool bmePresente      = dispositivoI2CPresente(BME680_I2C_ADDR);
  const bool sunlightPresente = dispositivoI2CPresente(SI115X_I2C_ADDR);

  if (bmePresente && !bmeOk)           bmeOk      = bme680.init();
  if (sunlightPresente && !sunlightOk) sunlightOk = si1151.Begin();
  if (!bmePresente)                    bmeOk      = false;
  if (!sunlightPresente)               sunlightOk = false;

  if (!bmeOk || !sunlightOk || bme680.read_sensor_data() != 0) {
    Serial.printf("[I2C ERROR] Fallo bus (0x76=%d, 0x53=%d)\n",
                  bmeOk, sunlightOk);
    lcd.setRGB(0, 0, 255);
    lcd.setCursor(0, 0);
    lcd.print("ERROR SENSOR I2C");
    lcd.setCursor(0, 1);
    lcd.print(!bmeOk ? "Revisar 0x76    " : "Revisar 0x53    ");
    return;
  }

  const float rawTemp = bme680.sensor_result_value.temperature;
  const float rawHum  = bme680.sensor_result_value.humidity;
  const float rawPres = bme680.sensor_result_value.pressure / 100.0f;
  const uint16_t vis  = si1151.ReadVisible();
  const uint16_t ir   = si1151.ReadIR();

  // Rechazo de lecturas corruptas o saturadas por desconexion de cable Grove
  if (isnan(rawTemp) || isnan(rawHum) || isnan(rawPres) ||
      rawTemp < -40.0f || rawTemp > 85.0f ||
      rawHum < 0.0f || rawHum > 100.0f ||
      rawPres < 300.0f || rawPres > 1600.0f ||
      vis == 0xFFFF || ir == 0xFFFF) {
    Serial.println("[I2C WARN] Lectura invalida o NaN descartada");
    return;
  }

  // Redondeo previo a 0.1 para evaluar identica cifra en Edge y en Flow
  const float temp = roundf(rawTemp * 10.0f) / 10.0f;
  const float hum  = roundf(rawHum  * 10.0f) / 10.0f;
  const float pres = roundf(rawPres * 10.0f) / 10.0f;

  char l1[17], l2[17];
  estadoActual = evaluarEstadoConHisteresis(temp, hum, pres, vis, ir,
                                            l1, sizeof(l1), l2, sizeof(l2));
  actualizarLCD(estadoActual, l1, l2);

  char isoTime[25];
  const bool horaValida = obtenerMarcaIso8601(isoTime, sizeof(isoTime));
  if (!horaValida) {
    // Evita insertar marcas 1970-01-01 en TimescaleDB antes del primer sync NTP
    Serial.printf("[LOCAL] T=%.1fC H=%.1f%% P=%.1fhPa Vis=%u IR=%u (esperando NTP)\n",
                  temp, hum, pres, vis, ir);
    return;
  }

  JsonDocument json;
  json["device_id"]           = GROUP_NAME;
  json["timestamp"]           = isoTime;
  json["latitude"]            = LATITUDE;
  json["longitude"]           = LONGITUDE;
  json["temperature"]         = temp;
  json["humidity"]            = hum;
  json["atmosphericPressure"] = pres;
  json["illuminance"]         = vis;
  json["ir"]                  = ir;

  char payload[PAYLOAD_MAX_BYTES];
  size_t n = serializeJson(json, payload, sizeof(payload));
  Serial.printf("[TELEMETRIA] (%u B) %s\n", (unsigned)n, payload);

  // Si restan tramas en cola se preserva estricto orden cronologico FIFO
  if (mqttClient.connected() && qCount == 0) {
    if (!mqttClient.publish(TOPIC_TELEMETRY.c_str(), payload)) {
      encolarOffline(payload);
      Serial.printf("[QUEUE] Fallo publish(); encolada (%u/%u)\n",
                    (unsigned)qCount, (unsigned)MAX_QUEUE);
    }
  } else {
    encolarOffline(payload);
    if (mqttClient.connected()) {
      drenarColaOffline();
    } else {
      Serial.printf("[OFFLINE] Sin MQTT; trama encolada (%u/%u)\n",
                    (unsigned)qCount, (unsigned)MAX_QUEUE);
    }
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  lcd.begin(16, 2);
  lcd.setRGB(0, 150, 255);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("VIGILANCIA G-03 ");
  lcd.setCursor(0, 1);
  lcd.print("Iniciando I2C...");

  bmeOk      = dispositivoI2CPresente(BME680_I2C_ADDR) && bme680.init();
  sunlightOk = dispositivoI2CPresente(SI115X_I2C_ADDR) && si1151.Begin();
  Serial.printf("[I2C] SDA=%u SCL=%u | 0x76=%s | 0x53=%s\n",
                I2C_SDA_PIN, I2C_SCL_PIN,
                bmeOk ? "OK" : "ERROR",
                sunlightOk ? "OK" : "ERROR");

  // Activar WIFI_STA antes de leer MAC evita direccion nula en ESP32-S3
  WiFi.mode(WIFI_STA);
  mqttClientId = String(GROUP_NAME) + "-" + WiFi.macAddress();

  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  // PubSubClient fija 256 B por defecto; insuficiente para JSON + topico MQTT
  mqttClient.setBufferSize(512);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  lastWifiRetryMs = millis();
}

void loop() {
  const unsigned long now = millis();

  gestionarConectividadNoBloqueante(now);

  if (now - lastTelemetryMs >= TELEMETRY_PERIOD_MS || lastTelemetryMs == 0) {
    lastTelemetryMs = now;
    procesarYEnviarTelemetria();
  }
}

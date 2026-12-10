// Librerías 

#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

// Configuración de Red 
const char* WIFI_SSID     = "SBC";       
const char* WIFI_PASSWORD = "SBCwifi$";  

const char* MQTT_HOST     = "mqtt.iot.etsisi.upm.es";        // Dominio del broker MQTT
const uint16_t MQTT_PORT  = 1883;                            // Puerto MQTT 
const String GROUP_NAME   = "grupo_03";         

// Coordenadas del sensor
const float LATITUDE  = 40.416775;
const float LONGITUDE = -3.703790;

// Topics de MQTT
const String TOPIC_TELEMETRY = "iot/" + GROUP_NAME + "/pfa/telemetry";
const String TOPIC_TEST      = "iot/" + GROUP_NAME + "/pfa/test";


// Definimos variables de red
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

// Definimos variables de los sensores
#define I2C_ADDR uint8_t(0x76)
rgb_lcd lcd;
Seeed_BME680 bme680(I2C_ADDR);
Si115X si1151;

// Temporizador para que no bloquee al conectarse
const unsigned long REFRESH_PERIOD = 2000;      // Cada 2 segundos 
unsigned long lastRefresh = 0;


// Funciones para conectarse a Wifi y MQTT
void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  Serial.println("Conectándose a la red Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
  }
  Serial.println("Conectado al Wifi");
  Serial.println("IP address: " + WiFi.localIP().toString());
}

void iniciarSNTP() {
  // Zona horaria España
  configTzTime(
    (char*)"CET-1CEST,M3.5.0,M10.5.0/3",
    (char*)"hora.roa.es",
    (char*)"minuto.roa.es"
  );

  Serial.println("Sincronizando hora con NTP");
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    delay(500);
  }
  Serial.println("Hora sincronizada");
}

// Devuelve formato "YYYY-MM-DD HH:MM:SS+01" 
String getIsoTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return "1970-01-01 00:00:00+00";
  }
  char buf[25];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S%z", &timeinfo);
  buf[22] = '\0'; // Recorta los minutos del offset (+0100 -> +01)
  return String(buf);
}

void mqttCallback(char* topic, uint8_t* payload, unsigned int length) {
  Serial.println("");
  Serial.println("");
  Serial.println("Mensaje recibido en: " + String(topic));
  JsonDocument json;
  deserializeJson(json, payload, length);
  serializeJson(json, Serial);
  Serial.println("");
  Serial.println("");

}

void reconnectMqtt() {
  while (!mqttClient.connected()) {
    Serial.println("Conectándose al broker MQTT");
    // Usamos el GROUP_NAME como Client ID
    if (mqttClient.connect(GROUP_NAME.c_str())) {
      Serial.println("Conectado al broker de MQTT");
      mqttClient.subscribe(TOPIC_TEST.c_str());
    } else {
      Serial.print("Fallo conexión MQTT, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" Reintentando en 2 segundos");
      delay(2000);
    }
  }
}

void initMqtt() {
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  reconnectMqtt();
}

// Parte de Sensores
void procesarYEnviarTelemetria() {
  // Lectura 
  bme680.read_sensor_data();
  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0; // Conversión a hPa
  float gas  = bme680.sensor_result_value.gas;

  uint16_t ir  = si1151.ReadIR();
  uint16_t vis = si1151.ReadVisible();

  // Alertas 
  int nivelAlerta = 0;
  String tituloAlerta = "";
  String valorAlerta = "";

  // Valores extremos (Rojo)
  if (temp > 38.0 || temp < 5.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: TEMP"; valorAlerta = String(temp, 1) + " C";
  } else if (hum > 85.0 || hum < 15.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: HUMEDAD"; valorAlerta = String(hum, 1) + " %";
  } else if (pres > 1500.0 || pres < 500.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: PRESION"; valorAlerta = String(pres, 1) + " hPa";
  } else if (vis > 2000) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: LUZ VIS"; valorAlerta = String(vis) + " lx";
  } else if (ir > 12500) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: LUZ IR"; valorAlerta = String(ir);
  }

  // Valores intermedios (Amarillo)
  if (nivelAlerta == 0) {
    if (temp > 30.0 || temp < 10.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: TEMPERAT."; valorAlerta = String(temp, 1) + " C";
    } else if (hum > 70.0 || hum < 25.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: HUMEDAD"; valorAlerta = String(hum, 1) + " %";
    } else if (pres > 1200 || pres < 700) {
      nivelAlerta = 1; tituloAlerta = "AVISO: PRESION"; valorAlerta = String(pres, 1) + " hPa";
    } else if (vis > 1000) {
      nivelAlerta = 1; tituloAlerta = "AVISO: LUZ VIS"; valorAlerta = String(vis) + " lx";
    } else if (ir > 900) {
      nivelAlerta = 1; tituloAlerta = "AVISO: LUZ IR"; valorAlerta = String(ir);
    }
  }

  // Mostrar en pantalla
  char bufferL1[17];
  char bufferL2[17];

  if (nivelAlerta == 2) {
    lcd.setRGB(255, 0, 0); // Rojo
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", tituloAlerta.c_str());
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", valorAlerta.c_str());
  } else if (nivelAlerta == 1) {
    lcd.setRGB(255, 180, 0); // Amarillo
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", tituloAlerta.c_str());
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", valorAlerta.c_str());
  } else {
    lcd.setRGB(0, 255, 0); // Verde
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "ESTADO: NORMAL");
    snprintf(bufferL2, sizeof(bufferL2), "T:%.1fC H:%.0f%%", temp, hum);
  }

  lcd.setCursor(0, 0);
  lcd.print(bufferL1);
  lcd.setCursor(0, 1);
  lcd.print(bufferL2);

  // Creación del JSON y publicación MQTT 
  JsonDocument json;

  // Campos 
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

  Serial.println("");
  Serial.println("Enviando Telemetría");
  Serial.println(payload);

  // Publicación MQTT
  mqttClient.publish(TOPIC_TELEMETRY.c_str(), payload.c_str());
}


// SetUp y Loop 
void setup() {
  
  Serial.begin(115200);
  
  Wire.begin(8, 9);
  
  // LCD
  lcd.begin(16, 2);
  lcd.setRGB(0, 150, 255);
  lcd.clear();

  // Sensores I2C
  bme680.init();
  si1151.Begin();

  // Inicializar Red, Hora y MQTT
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
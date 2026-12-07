# Exportación de chat de WhatsApp: IoT
Fecha de exportación: 7 de diciembre de 2026 a las 11:11

---

## 14 de septiembre de 2026

[14:04] __Los mensajes y las llamadas están cifrados de extremo a extremo. Nadie fuera de este chat, ni siquiera WhatsApp, puede leerlos ni escucharlos. Toca para obtener más información.__

[14:04] __+34 676 61 87 91 creó el grupo__

[14:04] __+34 676 61 87 91 añadió a Tú__

[14:06] **+34 676 61 87 91:** Falta uno

[16:45] **+34 676 61 87 91:** Nos metemos a un grupo o q

[17:02] **Tú:** el grupo 3 edta libre

[17:02] **Tú:** mañana vemos alguien que sobre

[17:03] **victor cdia:** Quien es el jefe de grupo?

[17:13] **+34 676 61 87 91:** Meteos uno de vosotros

[17:14] **Tú:** yo me meti sin jefe de grupo

[18:10] **+34 676 61 87 91:** Tienes que primero darle a si eres o no jefe y luego meterte al grupo

[18:10] **+34 676 61 87 91:** Yo he puesto que no y me he metido al 3

[18:11] **+34 676 61 87 91:** Que alguno de vosotros ponga q si y se neta

[18:11] **victor cdia:** Pues le doy yo

[18:13] **victor cdia:**
> _+34 676 61 87 91: Yo he puesto que no y me he metido al 3_
Y me he metido al 3

[18:24] **+34 676 61 87 91:** Vosotros habéis hecho lo del vídeo de inglés?

[18:24] **victor cdia:** No

[18:25] **victor cdia:** Pero hay tiempo hasta el miercoles no?

[18:25] **+34 676 61 87 91:** Porque está cerrada la entrega

[18:25] **+34 676 61 87 91:** Eso pensaba yo

[18:25] **victor cdia:** Vamos no me jodas

[18:25] **+34 676 61 87 91:** Ns si el finde lo abrió y lo cerro

[18:25] **+34 676 61 87 91:** O no lo ha abierto

[18:25] **+34 676 61 87 91:** Por eso pregunto

[18:39] **+34 659 60 06 35:** Pero no era escribir media cara?

[18:39] **+34 659 60 06 35:** Presentándote?

[20:22] **+34 676 61 87 91:** Ambas

[20:28] **+34 659 60 06 35:** Pues yo el video no lo he hecho

[20:28] **+34 659 60 06 35:** No he visto en ningún momento la tarea abierta

[20:28] **+34 659 60 06 35:** Sale en febrero de 2026

---

## 15 de septiembre de 2026

[9:10] **+34 659 60 06 35:** La de venir a clase?

[20:31] **Tú:** [Imagen] me ha escrito, sabeis quien es?

[20:52] **+34 659 60 06 35:** No se quién es

[20:52] **+34 659 60 06 35:** Pero ya somos 5

[20:52] **+34 659 60 06 35:** Se metió Alex está mañana

[20:53] __+34 659 60 06 35 añadió a +34 609 58 28 74__

[21:00] **Tú:**
> _+34 659 60 06 35: Se metió Alex está mañana_
perfect

---

## 17 de septiembre de 2026

[9:46] __[Notificación del sistema]__

[10:58] **victor cdia:** [Imagen]

[10:59] **+34 659 60 06 35:** [Imagen]

---

## 1 de octubre de 2026

[10:23] **victor cdia:** [Imagen]

[10:23] **victor cdia:** #include <Wire.h>
#include <rgb_lcd.h>
#include <Adafruit_BME680.h>

// ESP32-S3 I2C bus shared by the LCD and both sensors.
constexpr uint8_t SDA_PIN = 9;
constexpr uint8_t SCL_PIN = 6;
constexpr uint8_t BH1750_ADDRESS = 0x23; // ADDR tied to GND
constexpr uint8_t BH1750_CONT_HIRES = 0x10;

rgb_lcd lcd;
Adafruit_BME680 bme;
bool bmeReady = false;
bool bh1750Ready = false;
uint32_t lastReadMs = 0;
uint32_t lastDisplayMs = 0;
float lux = NAN;

bool startBH1750() {
  Wire.beginTransmission(BH1750_ADDRESS);
  Wire.write(BH1750_CONT_HIRES);
  return Wire.endTransmission() == 0;
}

bool startBME680() {
  if (!bme.begin(0x76)) return false; // SDO low; CS high for I2C
  bme.setTemperatureOversampling(BME680_OS_8X);
  bme.setHumidityOversampling(BME680_OS_2X);
  bme.setPressureOversampling(BME680_OS_4X);
  bme.setIIRFilterSize(BME680_FILTER_SIZE_3);
  bme.setGasHeater(320, 150);
  return true;
}

bool readBH1750(float &outLux) {
  Wire.requestFrom(BH1750_ADDRESS, (uint8_t)2);
  if (Wire.available() < 2) return false;
  uint16_t raw = ((uint16_t)Wire.read() << 8) | Wire.read();
  outLux = raw / 1.2f;
  return true;
}

// Lux moves the backlight blue -> cyan -> amber; BME temperature
// shifts it warmer/cooler, so both sensor modules influence the color.
void updateBacklight(float valueLux, float temperatureC) {
  float t = constrain(valueLux / 1000.0f, 0.0f, 1.0f);
  uint8_t r = (uint8_t)(8 + 247 * t);
  uint8_t g = (uint8_t)(20 + 195 * t);
  uint8_t b = (uint8_t)(255 - 235 * t);
  float warm = constrain((temperatureC - 10.0f) / 25.0f, 0.0f, 1.0f);
  r = (uint8_t)(r + (255 - r) * warm * 0.30f);
  b = (uint8_t)(b * (1.0f - 0.20f * warm));
  lcd.setRGB(r, g, b);
}

void setup() {
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);
  lcd.begin(16, 2);
  lcd.setRGB(8, 20, 90);
  lcd.setCursor(0, 0);
  lcd.print("Starting...");

  bmeReady = startBME680();
  bh1750Ready = startBH1750();
}

void loop() {
  uint32_t now = millis();

  if (now - lastReadMs >= 1000 || lastReadMs == 0) {
    lastReadMs = now;

    // Retry initialization after transient sensor/I2C failures.
    if (!bmeReady) bmeReady = startBME680();
    if (bmeReady && !bme.performReading()) bmeReady = false;

    if (!bh1750Ready) bh1750Ready = startBH1750();
    if (bh1750Ready) {
      float newLux;
      if (readBH1750(newLux)) lux = newLux;
      else bh1750Ready = false;
    }
  }

  if (now - lastDisplayMs >= 1000 || lastDisplayMs == 0) {
    lastDisplayMs = now;
    if (bmeReady && bh1750Ready && !isnan(lux)) {
      updateBacklight(lux, bme.temperature);
    }

    lcd.clear();
    lcd.setCursor(0, 0);
    if (bmeReady) {
      lcd.print("T:"); lcd.print(bme.temperature, 1); lcd.print("C H:");
      lcd.print(bme.humidity, 0); lcd.print("%");
    } else {
      lcd.print("BME680 error");
    }
    lcd.setCursor(0, 1);
    if (bh1750Ready && !isnan(lux)) {
      lcd.print("Light:"); lcd.print(lux, 0); lcd.print(" lx");
    } else {
      lcd.print("BH1750 error");
    }
  }
}

[10:32] **+34 659 60 06 35:** [Mensaje de album]

[10:32] **+34 659 60 06 35:** [Imagen]

[10:32] **+34 659 60 06 35:** [Imagen]

[10:33] **+34 659 60 06 35:** [Imagen] Versión humilde

[10:35] **+34 676 61 87 91:** [Mensaje de album]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Video]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Video]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:35] **+34 676 61 87 91:** [Imagen]

[10:36] **+34 676 61 87 91:** [Imagen]

---

## 7 de octubre de 2026

[9:28] **victor cdia:** [Imagen] #include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16,2);

// LiquidCrystal.h is the parallel-interface library. Use the
// simulator's compatible LCD API instead of the unavailable I2C class.
// Pins 5/4 are the existing SDA/SCL wiring, so initialize I2C explicitly.

void setup() {
  Wire.begin(5, 4);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(5,0);
  lcd.print("Hello");

  lcd.setCursor(5,1);
  lcd.print("World");
}

void loop() {
}

---

## 15 de octubre de 2026

[10:17] **victor cdia:** _Se eliminó este mensaje_

[10:18] **victor cdia:** '''
#include <Wire.h>

// Libreria Pantalla lcd
#include <rgb_lcd.h>

// Libreria Grove BME680
#include <seeed_bme680.h>

// Libreria Grove Sunlight Sensor
#include <Si115X.h>

#define I2C  uint8_t(0x76)

// pantalla lcd
rgb_lcd lcd;

// Grove BME680
Seeed_BME680 bme680(I2C);

// Grove Sunlight Sensor
Si115X si1151;



void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Wire.begin(8,9);
  lcd.begin(16,2);
  lcd.setRGB(0, 150, 255);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("HOLOA");
  delay(500);


  bme680.init();

  si1151.Begin();


}

void loop() {

// *Grove bme680 sensor*
  //leer datos 
  bme680.read_sensor_data();                              
  //mostrar datos, acepta  .temperature  .gas  .humidity  .pressure
  Serial.println(bme680.sensor_result_value.temperature); 

// **Grove Sunlight Sensor ***
  // mostrar datos, acepta IR, luz visible
  Serial.println(si1151.ReadIR()); 
  Serial.println(si1151.ReadVisible());


  delay(2000);
}
'''

[10:28] **victor cdia:** _Se eliminó este mensaje_

[10:30] **victor cdia:** _Se eliminó este mensaje_

[10:31] **victor cdia:** #include <Wire.h>

// Libreria Pantalla lcd
#include <rgb_lcd.h>

// Libreria Grove BME680
#include <seeed_bme680.h>

// Libreria Grove Sunlight Sensor
#include <Si115X.h>

#define I2C  uint8_t(0x76)

// pantalla lcd
rgb_lcd lcd;

// Grove BME680
Seeed_BME680 bme680(I2C);

// Grove Sunlight Sensor
Si115X si1151;



void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  Wire.begin(8,9);
  lcd.begin(16,2);
  lcd.setRGB(0, 150, 255);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("HOLOA");
  delay(500);


  bme680.init();

  si1151.Begin();


}

void loop() {

// *Grove bme680 sensor*
  //leer datos 
  bme680.read_sensor_data();                              
  //mostrar datos, acepta  .temperature  .gas  .humidity  .pressure
  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0; // en hPa
  float gas  = bme680.sensor_result_value.gas;

  Serial.println(bme680.sensor_result_value.temperature); 
  Serial.println(hum);
  Serial.println(pres);
  Serial.println(gas);

// **Grove Sunlight Sensor ***
  // mostrar datos, acepta IR, luz visible
  uint16_t ir  = si1151.ReadIR();
  uint16_t vis = si1151.ReadVisible();

  Serial.println(si1151.ReadIR()); 
  Serial.println(si1151.ReadVisible());

  // Evaluacion del estado de los sensores (0: Normal/Verde, 1: Aviso/Amarillo, 2: Extremo/Rojo)
  int nivelAlerta = 0;
  String tituloAlerta = "";
  String valorAlerta = "";

  // 1. Evaluacion de valores EXTREMOS (Rojo)
  if (temp > 38.0 || temp < 5.0) {
    nivelAlerta = 2;
    tituloAlerta = "EXTREMO: TEMP";
    valorAlerta = String(temp, 1) + " C";
  } else if (hum > 85.0 || hum < 15.0) {
    nivelAlerta = 2;
    tituloAlerta = "EXTREMO: HUMEDAD";
    valorAlerta = String(hum, 1) + " %";
  } else if (gas > 0 && gas < 50000) { // Menor resistencia indica presencia de gas
    nivelAlerta = 2;
    tituloAlerta = "EXTREMO: GAS VOC";
    valorAlerta = String((int)gas) + " Ohm";
  } else if (pres > 1050.0 || pres < 950.0) {
    nivelAlerta = 2;
    tituloAlerta = "EXTREMO: PRESION";
    valorAlerta = String(pres, 1) + " hPa";
  } else if (vis > 2500) {
    nivelAlerta = 2;
    tituloAlerta = "EXTREMO: LUZ VIS";
    valorAlerta = String(vis) + " lx";
  } else if (ir > 1800) {
    nivelAlerta = 2;
    tituloAlerta = "EXTREMO: LUZ IR";
    valorAlerta = String(ir);
  }

  // 2. Evaluacion de valores CERCANOS A EXTREMO (Amarillo)
  if (nivelAlerta == 0) {
    if (temp > 30.0 || temp < 15.0) {
      nivelAlerta = 1;
      tituloAlerta = "AVISO: TEMPERAT.";
      valorAlerta = String(temp, 1) + " C";
    } else if (hum > 70.0 || hum < 25.0) {
      nivelAlerta = 1;
      tituloAlerta = "AVISO: HUMEDAD";
      valorAlerta = String(hum, 1) + " %";
    } else if (gas > 0 && gas < 100000) {
      nivelAlerta = 1;
      tituloAlerta = "AVISO: GAS VOC";
      valorAlerta = String((int)gas) + " Ohm";
    } else if (pres > 1030.0 || pres < 980.0) {
      nivelAlerta = 1;
      tituloAlerta = "AVISO: PRESION";
      valorAlerta = String(pres, 1) + " hPa";
    } else if (vis > 1200) {
      nivelAlerta = 1;
      tituloAlerta = "AVISO: LUZ VIS";
      valorAlerta = String(vis) + " lx";
    } else if (ir > 900) {
      nivelAlerta = 1;
      tituloAlerta = "AVISO: LUZ IR";
      valorAlerta = String(ir);
    }
  }

  // 3. Pintar pantalla y mostrar causa
  char bufferL1[17];
  char bufferL2[17];

  if (nivelAlerta == 2) {
    // Rojo: Valor extremo detectado
    lcd.setRGB(255, 0, 0);
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", tituloAlerta.c_str());
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", valorAlerta.c_str());
  } else if (nivelAlerta == 1) {
    // Amarillo: Valor cercano al limite
    lcd.setRGB(255, 180, 0);
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", tituloAlerta.c_str());
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", valorAlerta.c_str());
  } else {
    // Verde: Todos los sensores dentro del rango normal
    lcd.setRGB(0, 255, 0);
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "ESTADO: NORMAL");
    snprintf(bufferL2, sizeof(bufferL2), "T:%.1fC H:%.0f%%", temp, hum);
  }

  lcd.setCursor(0, 0);
  lcd.print(bufferL1);
  lcd.setCursor(0, 1);
  lcd.print(bufferL2);

  delay(2000);
}

[10:41] **victor cdia:** [Documento] holoa.ino

[13:09] **+34 676 61 87 91:** [Mensaje de album]

[13:09] **+34 676 61 87 91:** [Imagen]

[13:09] **+34 676 61 87 91:** [Imagen]

[13:09] **+34 676 61 87 91:** [Imagen]

[13:09] **+34 676 61 87 91:** [Imagen]

[13:09] **+34 676 61 87 91:** [Imagen]

[19:32] **Tú:** https://docs.google.com/document/d/1_4fhC4_MXtR_Njuq4_YVWHsAcFIOooJZh9CKGs46qvw/edit?usp=sharing

[19:33] **Tú:** para hacer la ficha tecnica

[19:33] **Tú:** luego lo pasamos a algo mas pro

[19:33] **Tú:** y el boceto a ver si lo hago

[20:00] **+34 676 61 87 91:** Eres una máquina

[20:05] **+34 659 60 06 35:** Niceee

---

## 22 de octubre de 2026

[9:29] **victor cdia:** {
"device_id": "grupo_00",
"timestamp": "2026-09-01 09:00:00+01",
"latitude": 40.416775,
"longitude": -3.703790,
"temperature": 17.5,
"humidity": 51,
"atmosphericPressure": 949.1,
"illuminance": 51,
"ir": 949.1}

[9:30] **victor cdia:** [Documento] Memoria_Proyecto_IoT_26_27_1.pdf.pdf

[9:35] **+34 676 61 87 91:** Para unificar todo y cumplir con los requisitos técnicos del proyecto de *Vigilancia ambiental forestal*, necesitas combinar las piezas clave de los ejemplos anteriores (excluyendo el servidor web, que no se pide en la infraestructura del proyecto):

1. *Tu código actual de hardware:* Lectura por I2C del sensor ambiental BME680 y del sensor solar Sunlight Sensor v2.0 (R1), lógica de estados con pantalla LCD RGB (R2) y registro por consola serie (R3).


2. *El Código 3 (Cliente SNTP):* Necesario para obtener la marca temporal (timestamp) exacta en formato ISO 8601 (getIsoTime()) que exige el estándar del proyecto (R5).


3. *El Código 4 (Cliente Wi-Fi + MQTT + JSON):* Necesario para conectarse a la red Wi-Fi, empaquetar las lecturas en el formato JSON estandarizado y publicarlas en el tópico oficial iot/<grupo>/pfa/telemetry usando un temporizador no bloqueante (millis()) en lugar de delay(2000) para no desconectar el cliente MQTT (R4, R5).



---

## Código Unificado Completo

Sustituye los datos de configuración (WIFI_SSID, WIFI_PASSWORD, MQTT_HOST, MQTT_PORT y GROUP_NAME) por los de tu laboratorio o grupo:

cpp
#include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// Librerías de los componentes hardware
#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

// --------- Configuración de Red y Proyecto ----------
const char* WIFI_SSID     = "ROUTER_SSID";      // Cambiar por tu red Wi-Fi
const char* WIFI_PASSWORD = "ROUTER_PASSWORD";  // Cambiar por tu contraseña

const char* MQTT_HOST     = "MQTT_HOST";        // IP o dominio del broker MQTT
const uint16_t MQTT_PORT  = 1883;               // Puerto MQTT (por defecto 1883)
const String GROUP_NAME   = "grupo_00";         // Identificador inequívoco de vuestro grupo

// Coordenadas fijas del nodo (Ejemplo: Madrid)
const float LATITUDE  = 40.416775;
const float LONGITUDE = -3.703790;

// Tópicos oficiales según la estandarización común del proyecto
const String TOPIC_TELEMETRY = "iot/" + GROUP_NAME + "/pfa/telemetry";
const String TOPIC_TEST      = "iot/" + GROUP_NAME + "/pfa/test";
const String TOPIC_EVENT     = "iot/" + GROUP_NAME + "/pfa/event";

// --------- Objetos de Red y Hardware ----------
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

#define I2C_ADDR uint8_t(0x76)
rgb_lcd lcd;
Seeed_BME680 bme680(I2C_ADDR);
Si115X si1151;

// --------- Temporizador no bloqueante ----------
const unsigned long REFRESH_PERIOD = 2000; // Medir y enviar cada 2 segundos (2000 ms)
unsigned long lastRefresh = 0;

// ================================================================
// 1. FUNCIONES DE CONECTIVIDAD Y TIEMPO (Códigos 3 y 4)
// ================================================================

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  Serial.println("📡 Conectándose a la red Wi-Fi...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print("● ");
    delay(1000);
  }
  Serial.println("\n# Conexión Wi-Fi exitosa #");
  Serial.println("IP address: " + WiFi.localIP().toString());
}

void iniciarSNTP() {
  // Zona horaria España peninsular con cambio verano/invierno automático
  configTzTime(
    (char*)"CET-1CEST,M3.5.0,M10.5.0/3",
    (char*)"hora.roa.es",
    (char*)"minuto.roa.es"
  );

  Serial.println("⏳ Sincronizando hora con NTP...");
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    Serial.print("● ");
    delay(500);
  }
  Serial.println("\n⏳ Hora inicial sincronizada correctamente");
}

// Devuelve formato "YYYY-MM-DD HH:MM:SS+01" requerido en la especificación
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
  Serial.println("Mensaje recibido en: " + String(topic));
  JsonDocument json;
  deserializeJson(json, payload, length);
  serializeJson(json, Serial);
  Serial.println("");
}

void reconnectMqtt() {
  while (!mqttClient.connected()) {
    Serial.println("# Conectándose al broker MQTT #");
    // Usamos el GROUP_NAME como Client ID
    if (mqttClient.connect(GROUP_NAME.c_str())) {
      Serial.println("# Conectado al broker de MQTT #");
      mqttClient.subscribe(TOPIC_TEST.c_str());
    } else {
      Serial.print("Fallo conexión MQTT, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" Reintentando en 2 segundos...");
      delay(2000);
    }
  }
}

void initMqtt() {
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  reconnectMqtt();
}

// ================================================================
// 2. LÓGICA DE SENSORES, PANTALLA LCD Y ENVÍO MQTT
// ================================================================

void procesarYEnviarTelemetria() {
  // --- A. Lectura de Sensores (R1) ---
  bme680.read_sensor_data();
  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0; // Conversión a hPa
  float gas  = bme680.sensor_result_value.gas;

  uint16_t ir  = si1151.ReadIR();
  uint16_t vis = si1151.ReadVisible();

  // --- B. Evaluación de Alertas y Pantalla LCD Local (R2) ---
  int nivelAlerta = 0;
  String tituloAlerta = "";
  String valorAlerta = "";

  // 1. Evaluación de valores EXTREMOS (Rojo)
  if (temp > 38.0 || temp < 5.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: TEMP"; valorAlerta = String(temp, 1) + " C";
  } else if (hum > 85.0 || hum < 15.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: HUMEDAD"; valorAlerta = String(hum, 1) + " %";
  } else if (gas > 0 && gas < 50000) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
  } else if (pres > 1050.0 || pres < 950.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: PRESION"; valorAlerta = String(pres, 1) + " hPa";
  } else if (vis > 2500) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: LUZ VIS"; valorAlerta = String(vis) + " lx";
  } else if (ir > 1800) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: LUZ IR"; valorAlerta = String(ir);
  }

  // 2. Evaluación de valores CERCANOS A EXTREMO (Amarillo)
  if (nivelAlerta == 0) {
    if (temp > 30.0 || temp < 15.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: TEMPERAT."; valorAlerta = String(temp, 1) + " C";
    } else if (hum > 70.0 || hum < 25.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: HUMEDAD"; valorAlerta = String(hum, 1) + " %";
    } else if (gas > 0 && gas < 100000) {
      nivelAlerta = 1; tituloAlerta = "AVISO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
    } else if (pres > 1030.0 || pres < 980.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: PRESION"; valorAlerta = String(pres, 1) + " hPa";
    } else if (vis > 1200) {
      nivelAlerta = 1; tituloAlerta = "AVISO: LUZ VIS"; valorAlerta = String(vis) + " lx";
    } else if (ir > 900) {
      nivelAlerta = 1; tituloAlerta = "AVISO: LUZ IR"; valorAlerta = String(ir);
    }
  }

  // 3. Pintar pantalla LCD 16x2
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

  // --- C. Construcción del JSON y Publicación MQTT (R3, R4, R5) ---
  JsonDocument json;

  // Campos mínimos obligatorios según la tabla de Estandarización Común
  json["device_id"]           = GROUP_NAME;
  json["timestamp"]           = getIsoTime();
  json["latitude"]            = LATITUDE;
  json["longitude"]           = LONGITUDE;
  json["temperature"]         = round(temp * 10.0) / 10.0; // Redondeo a 1 decimal
  json["humidity"]            = round(hum * 10.0) / 10.0;
  json["atmosphericPressure"] = round(pres * 10.0) / 10.0;
  json["illuminance"]         = (float)vis;
  json["ir"]                  = (float)ir;

  // NOTA: Como la memoria indica que el núcleo mínimo "puede ser ampliado", 
  // puedes descomentar la siguiente línea si queréis mandar también el gas:
  // json["gas"] = gas;

  String payload;
  serializeJson(json, payload);

  // Diagnóstico por consola (R3)
  Serial.println("--- Enviando Telemetría ---");
  Serial.println(payload);

  // Publicación MQTT (R4)
  mqttClient.publish(TOPIC_TELEMETRY.c_str(), payload.c_str());
}

// ================================================================
// 3. SETUP Y LOOP PRINCIPAL
// ================================================================

void setup() {
  // Unificamos la velocidad del puerto serie a 115200 (estándar en ESP32)
  Serial.begin(115200);
  
  // Inicialización del bus I2C en los pines 8 (SDA) y 9 (SCL) del ESP32-S3
  Wire.begin(8, 9);
  
  // Inicializar LCD
  lcd.begin(16, 2);
  lcd.setRGB(0, 150, 255);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("INICIANDO NODO..");

  // Inicializar Sensores I2C
  bme680.init();
  si1151.Begin();

  // Inicializar Red, Hora NTP y MQTT
  initWiFi();
  iniciarSNTP();
  initMqtt();

  lcd.clear();
}

void loop() {
  // Asegurar que la conexión MQTT sigue activa y procesar mensajes entrantes
  if (!mqttClient.connected()) {
    reconnectMqtt();
  }
  mqttClient.loop();

  // Temporizador no bloqueante (sustituye al delay(2000) original)
  unsigned long now = millis();
  if (now - lastRefresh >= REFRESH_PERIOD) {
    lastRefresh = now;
    procesarYEnviarTelemetria();
  }
}



---

## Cambios Clave Realizados para Cumplir con la Memoria del Proyecto

* *Alineación con la Estandarización Común (Página 7):*
* Se ha configurado el tópico de salida exactamente como exige la documentación: iot/<grupo>/pfa/telemetry.


* El objeto JsonDocument utiliza los nombres exactos de las claves requeridas (device_id, timestamp, latitude, longitude, temperature, humidity, atmosphericPressure, illuminance, ir) y convierte los valores numéricos a tipos decimales (float) en lugar de enviarlos como texto (String), tal como especifica la tabla del proyecto.




* *Eliminación de delay(2000) por millis():* En tu código de sensores original usabas delay(2000) al final del loop(). Al integrar *MQTT* (PubSubClient), no se debe bloquear el procesador con delay largos porque mqttClient.loop() necesita ejecutarse continuamente para mantener viva la conexión con el broker. Se ha sustituido por el temporizador no bloqueante de los ejemplos.
* *Reconectividad Automática MQTT:* Se ha añadido la función reconnectMqtt() para que, si se produce un microcorte de Wi-Fi o del broker, el nodo vuelva a conectarse por sí solo sin quedarse colgado.
* *Unificación del Puerto Serie (115200 baudios):* Tu código de sensores usaba 9600 y los ejemplos de red usaban 115200. Se ha dejado en 115200 baudios (recuerda cambiar la velocidad en el Monitor Serie de tu IDE para ver bien los textos y el diagnóstico JSON exigido en el requisito *R3*).

[10:03] **victor cdia:** _Se eliminó este mensaje_

[10:11] **victor cdia:** _Se eliminó este mensaje_

[10:28] **victor cdia:** #include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// Librerías de los componentes hardware
#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

// --------- Configuración de Red y Proyecto ----------
const char* WIFI_SSID     = "SBC";      // Cambiar por tu red Wi-Fi
const char* WIFI_PASSWORD = "SBCwifi$";  // Cambiar por tu contraseña

const char* MQTT_HOST     = "iot.etsisi.upm.es";        // IP o dominio del broker MQTT
const uint16_t MQTT_PORT  = 1883;               // Puerto MQTT (por defecto 1883)
const String GROUP_NAME   = "grupo_03";         // Identificador inequívoco de vuestro grupo

// Coordenadas fijas del nodo (Ejemplo: Madrid)
const float LATITUDE  = 40.416775;
const float LONGITUDE = -3.703790;

// Tópicos oficiales según la estandarización común del proyecto
const String TOPIC_TELEMETRY = "iot/" + GROUP_NAME + "/pfa/telemetry";
const String TOPIC_TEST      = "iot/" + GROUP_NAME + "/pfa/test";
const String TOPIC_EVENT     = "iot/" + GROUP_NAME + "/pfa/event";

// --------- Objetos de Red y Hardware ----------
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

#define I2C_ADDR uint8_t(0x76)
rgb_lcd lcd;
Seeed_BME680 bme680(I2C_ADDR);
Si115X si1151;

// --------- Temporizador no bloqueante ----------
const unsigned long REFRESH_PERIOD = 2000; // Medir y enviar cada 2 segundos (2000 ms)
unsigned long lastRefresh = 0;

// ================================================================
// 1. FUNCIONES DE CONECTIVIDAD Y TIEMPO (Códigos 3 y 4)
// ================================================================

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  Serial.println("📡 Conectándose a la red Wi-Fi...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print("● ");
    delay(1000);
  }
  Serial.println("\n# Conexión Wi-Fi exitosa #");
  Serial.println("IP address: " + WiFi.localIP().toString());
}

void iniciarSNTP() {
  // Zona horaria España peninsular con cambio verano/invierno automático
  configTzTime(
    (char*)"CET-1CEST,M3.5.0,M10.5.0/3",
    (char*)"hora.roa.es",
    (char*)"minuto.roa.es"
  );

  Serial.println("⏳ Sincronizando hora con NTP...");
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    Serial.print("● ");
    delay(500);
  }
  Serial.println("\n⏳ Hora inicial sincronizada correctamente");
}

// Devuelve formato "YYYY-MM-DD HH:MM:SS+01" requerido en la especificación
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
  Serial.println("Mensaje recibido en: " + String(topic));
  JsonDocument json;
  deserializeJson(json, payload, length);
  serializeJson(json, Serial);
  Serial.println("");
}

void reconnectMqtt() {
  while (!mqttClient.connected()) {
    Serial.println("# Conectándose al broker MQTT #");
    // Usamos el GROUP_NAME como Client ID
    if (mqttClient.connect(GROUP_NAME.c_str())) {
      Serial.println("# Conectado al broker de MQTT #");
      mqttClient.subscribe(TOPIC_TEST.c_str());
    } else {
      Serial.print("Fallo conexión MQTT, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" Reintentando en 2 segundos...");
      delay(2000);
    }
  }
}

void initMqtt() {
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  reconnectMqtt();
}

// ================================================================
// 2. LÓGICA DE SENSORES, PANTALLA LCD Y ENVÍO MQTT
// ================================================================

void procesarYEnviarTelemetria() {
  // --- A. Lectura de Sensores (R1) ---
  bme680.read_sensor_data();
  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0; // Conversión a hPa
  float gas  = bme680.sensor_result_value.gas;

  uint16_t ir  = si1151.ReadIR();
  uint16_t vis = si1151.ReadVisible();

  // --- B. Evaluación de Alertas y Pantalla LCD Local (R2) ---
  int nivelAlerta = 0;
  String tituloAlerta = "";
  String valorAlerta = "";

  // 1. Evaluación de valores EXTREMOS (Rojo)
  if (temp > 38.0 || temp < 5.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: TEMP"; valorAlerta = String(temp, 1) + " C";
  } else if (hum > 85.0 || hum < 15.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: HUMEDAD"; valorAlerta = String(hum, 1) + " %";
  } else if (gas > 0 && gas < 50000) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
  } else if (pres > 1050.0 || pres < 950.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: PRESION"; valorAlerta = String(pres, 1) + " hPa";
  } else if (vis > 2500) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: LUZ VIS"; valorAlerta = String(vis) + " lx";
  } else if (ir > 1800) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: LUZ IR"; valorAlerta = String(ir);
  }

  // 2. Evaluación de valores CERCANOS A EXTREMO (Amarillo)
  if (nivelAlerta == 0) {
    if (temp > 30.0 || temp < 15.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: TEMPERAT."; valorAlerta = String(temp, 1) + " C";
    } else if (hum > 70.0 || hum < 25.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: HUMEDAD"; valorAlerta = String(hum, 1) + " %";
    } else if (gas > 0 && gas < 100000) {
      nivelAlerta = 1; tituloAlerta = "AVISO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
    } else if (pres > 1030.0 || pres < 980.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: PRESION"; valorAlerta = String(pres, 1) + " hPa";
    } else if (vis > 1200) {
      nivelAlerta = 1; tituloAlerta = "AVISO: LUZ VIS"; valorAlerta = String(vis) + " lx";
    } else if (ir > 900) {
      nivelAlerta = 1; tituloAlerta = "AVISO: LUZ IR"; valorAlerta = String(ir);
    }
  }

  // 3. Pintar pantalla LCD 16x2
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

  // --- C. Construcción del JSON y Publicación MQTT (R3, R4, R5) ---
  JsonDocument json;

  // Campos mínimos obligatorios según la tabla de Estandarización Común
  json["device_id"]           = GROUP_NAME;
  json["timestamp"]           = getIsoTime();
  json["latitude"]            = LATITUDE;
  json["longitude"]           = LONGITUDE;
  json["temperature"]         = round(temp * 10.0) / 10.0; // Redondeo a 1 decimal
  json["humidity"]            = round(hum * 10.0) / 10.0;
  json["atmosphericPressure"] = round(pres * 10.0) / 10.0;
  json["illuminance"]         = (float)vis;
  json["ir"]                  = (float)ir;

  // NOTA: Como la memoria indica que el núcleo mínimo "puede ser ampliado", 
  // puedes descomentar la siguiente línea si queréis mandar también el gas:
  // json["gas"] = gas;

  String payload;
  serializeJson(json, payload);

  // Diagnóstico por consola (R3)
  Serial.println("--- Enviando Telemetría ---");
  Serial.println(payload);

  // Publicación MQTT (R4)
  mqttClient.publish(TOPIC_TELEMETRY.c_str(), payload.c_str());
}

// ================================================================
// 3. SETUP Y LOOP PRINCIPAL
// ================================================================

void setup() {
  // Unificamos la velocidad del puerto serie a 115200 (estándar en ESP32)
  Serial.begin(115200);
  
  // Inicialización del bus I2C en los pines 8 (SDA) y 9 (SCL) del ESP32-S3
  Wire.begin(8, 9);
  
  // Inicializar LCD
  lcd.begin(16, 2);
  lcd.setRGB(0, 150, 255);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("INICIANDO NODO..");

  // Inicializar Sensores I2C
  bme680.init();
  si1151.Begin();

  // Inicializar Red, Hora NTP y MQTT
  initWiFi();
  iniciarSNTP();
  initMqtt();

  lcd.clear();
}

void loop() {
  // Asegurar que la conexión MQTT sigue activa y procesar mensajes entrantes
  if (!mqttClient.connected()) {
    reconnectMqtt();
  }
  mqttClient.loop();

  // Temporizador no bloqueante (sustituye al delay(2000) original)
  unsigned long now = millis();
  if (now - lastRefresh >= REFRESH_PERIOD) {
    lastRefresh = now;
    procesarYEnviarTelemetria();
  }
}

[10:32] **victor cdia:** #include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// --------- WiFi ---------- 
const char* SSID = "SBC";
const char* PASSWORD = "SBCwifi$";

// --------- Broker MQTT ---------- 
const char* MQTT_HOST = "iot.etsisi.upm.es";
const uint16_t MQTT_PORT = 1883;
const char* GROUP_NAME = "grupo_03";  // Sustituir nn por numero de grupo. P. Ej: grupo_00

WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

// --------- Temporizador ----------
const unsigned long REFRESH_PERIOD = 1000;  // 1 segundo
unsigned long lastRefresh = 0;

// Contador para el ejemplo
unsigned int contador = 0;

// ------- WiFi STA -------
void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(SSID, PASSWORD);
  
  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Conectándose a la red Wi-Fi ...");
    delay(1000);
  }
  Serial.println("\n# Conexión Wi-Fi exitosa #");

  Serial.println("IP address: " + WiFi.localIP().toString());
}

// ------- MQTT Subscription CallBacks -------
void mqttCallback(char* topic, uint8_t* payload, unsigned int length){
  Serial.println("Received msg on: " + String(topic));

  // Parsear JSON
  JsonDocument json;
  deserializeJson(json, payload);

  // Mostrar por puerto serie el JSON
  serializeJson(json, Serial);
  Serial.println("");

  // Lógica del programa
  if(String(topic) == "iot/"+String(GROUP_NAME)+"/in"){

  }
}

// ------- MQTT -------
void initMqtt(){
  Serial.println("# Conectándose al broker MQTT #");
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);

  mqttClient.connect(GROUP_NAME);
  while(!mqttClient.connected()){
    Serial.println("Connecting to MQTT Broker ...");
    delay(1000);
  }
  Serial.println("# Conectado al broker de MQTT #");
  Serial.println("# host: " + String(MQTT_HOST));
  Serial.println("# port: " + String(MQTT_PORT));
  Serial.println("# # # # # # # # # # # # # # # #");

  // Declaración de los Topics a los que se va a suscribir
  mqttClient.subscribe(("iot/" + String(GROUP_NAME) + "/in").c_str());
}

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200); // Inizializar puerto Serie
  Serial.println("Configurando Sketch");

  initWiFi(); // Iniciar conexión Wifi
  initMqtt(); // Iniciar Servidor Web

  Serial.println("Iniciando Sketch"); // Mostrar mensaje de inicio de funcionamiento
}

unsigned long now;
void loop() {
  // put your main code here, to run repeatedly:
  mqttClient.loop();
  
  // "Esperara no bloqueante" el tiempo deseado (millisecs) entre mediciones consecutivas
  now = millis();
  if (now - lastRefresh >= REFRESH_PERIOD) {
    lastRefresh = now;

    String payload;
    JsonDocument json;

    // Poblar el JSON
    json["sensor"] = "Contador";
    json["value"] = (String)contador++;
    
    // Enviar el JSON por MQTT
    serializeJson(json, payload);
    mqttClient.publish(("iot/"+String(GROUP_NAME)+"/out").c_str(), payload.c_str());
  }
}

[10:32] **victor cdia:**
> _victor cdia: #include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// Librerías de los componentes hardware
#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

// --------- Configuración de Red y Proyecto ----------
const char* WIFI_SSID     = "SBC";      // Cambiar por tu red Wi-Fi
const char* WIFI_PASSWORD = "SBCwifi$";  // Cambiar por tu contraseña

const char* MQTT_HOST     = "iot.etsisi.upm.es";        // IP o dominio del broker MQTT
const uint16_t MQTT_PORT  = 1883;               // Puerto MQTT (por defecto 1883)
const String GROUP_NAME   = "grupo_03";         // Identificador inequívoco de vuestro grupo

// Coordenadas fijas del nodo (Ejemplo: Madrid)
const float LATITUDE  = 40.416775;
const float LONGITUDE = -3.703790;

// Tópicos oficiales según la estandarización común del proyecto
const String TOPIC_TELEMETRY = "iot/" + GROUP_NAME + "/pfa/telemetry";
const String TOPIC_TEST      = "iot/" + GROUP_NAME + "/pfa/test";
const String TOPIC_EVENT     = "iot/" + GROUP_NAME + "/pfa/event";

// --------- Objetos de Red y Hardware ----------
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

#define I2C_ADDR uint8_t(0x76)
rgb_lcd lcd;
Seeed_BME680 bme680(I2C_ADDR);
Si115X si1151;

// --------- Temporizador no bloqueante ----------
const unsigned long REFRESH_PERIOD = 2000; // Medir y enviar cada 2 segundos (2000 ms)
unsigned long lastRefresh = 0;

// ================================================================
// 1. FUNCIONES DE CONECTIVIDAD Y TIEMPO (Códigos 3 y 4)
// ================================================================

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  Serial.println("📡 Conectándose a la red Wi-Fi...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print("● ");
    delay(1000);
  }
  Serial.println("\n# Conexión Wi-Fi exitosa #");
  Serial.println("IP address: " + WiFi.localIP().toString());
}

void iniciarSNTP() {
  // Zona horaria España peninsular con cambio verano/invierno automático
  configTzTime(
    (char*)"CET-1CEST,M3.5.0,M10.5.0/3",
    (char*)"hora.roa.es",
    (char*)"minuto.roa.es"
  );

  Serial.println("⏳ Sincronizando hora con NTP...");
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    Serial.print("● ");
    delay(500);
  }
  Serial.println("\n⏳ Hora inicial sincronizada correctamente");
}

// Devuelve formato "YYYY-MM-DD HH:MM:SS+01" requerido en la especificación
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
  Serial.println("Mensaje recibido en: " + String(topic));
  JsonDocument json;
  deserializeJson(json, payload, length);
  serializeJson(json, Serial);
  Serial.println("");
}

void reconnectMqtt() {
  while (!mqttClient.connected()) {
    Serial.println("# Conectándose al broker MQTT #");
    // Usamos el GROUP_NAME como Client ID
    if (mqttClient.connect(GROUP_NAME.c_str())) {
      Serial.println("# Conectado al broker de MQTT #");
      mqttClient.subscribe(TOPIC_TEST.c_str());
    } else {
      Serial.print("Fallo conexión MQTT, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" Reintentando en 2 segundos...");
      delay(2000);
    }
  }
}

void initMqtt() {
  mqttClient.setServer(MQTT_HOST, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  reconnectMqtt();
}

// ================================================================
// 2. LÓGICA DE SENSORES, PANTALLA LCD Y ENVÍO MQTT
// ================================================================

void procesarYEnviarTelemetria() {
  // --- A. Lectura de Sensores (R1) ---
  bme680.read_sensor_data();
  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0; // Conversión a hPa
  float gas  = bme680.sensor_result_value.gas;

  uint16_t ir  = si1151.ReadIR();
  uint16_t vis = si1151.ReadVisible();

  // --- B. Evaluación de Alertas y Pantalla LCD Local (R2) ---
  int nivelAlerta = 0;
  String tituloAlerta = "";
  String valorAlerta = "";

  // 1. Evaluación de valores EXTREMOS (Rojo)
  if (temp > 38.0 || temp < 5.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: TEMP"; valorAlerta = String(temp, 1) + " C";
  } else if (hum > 85.0 || hum < 15.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: HUMEDAD"; valorAlerta = String(hum, 1) + " %";
  } else if (gas > 0 && gas < 50000) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
  } else if (pres > 1050.0 || pres < 950.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: PRESION"; valorAlerta = String(pres, 1) + " hPa";
  } else if (vis > 2500) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: LUZ VIS"; valorAlerta = String(vis) + " lx";
  } else if (ir > 1800) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: LUZ IR"; valorAlerta = String(ir);
  }

  // 2. Evaluación de valores CERCANOS A EXTREMO (Amarillo)
  if (nivelAlerta == 0) {
    if (temp > 30.0 || temp < 15.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: TEMPERAT."; valorAlerta = String(temp, 1) + " C";
    } else if (hum > 70.0 || hum < 25.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: HUMEDAD"; valorAlerta = String(hum, 1) + " %";
    } else if (gas > 0 && gas < 100000) {
      nivelAlerta = 1; tituloAlerta = "AVISO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
    } else if (pres > 1030.0 || pres < 980.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: PRESION"; valorAlerta = String(pres, 1) + " hPa";
    } else if (vis > 1200) {
      nivelAlerta = 1; tituloAlerta = "AVISO: LUZ VIS"; valorAlerta = String(vis) + " lx";
    } else if (ir > 900) {
      nivelAlerta = 1; tituloAlerta = "AVISO: LUZ IR"; valorAlerta = String(ir);
    }
  }

  // 3. Pintar pantalla LCD 16x2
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

  // --- C. Construcción del JSON y Publicación MQTT (R3, R4, R5) ---
  JsonDocument json;

  // Campos mínimos obligatorios según la tabla de Estandarización Común
  json["device_id"]           = GROUP_NAME;
  json["timestamp"]           = getIsoTime();
  json["latitude"]            = LATITUDE;
  json["longitude"]           = LONGITUDE;
  json["temperature"]         = round(temp * 10.0) / 10.0; // Redondeo a 1 decimal
  json["humidity"]            = round(hum * 10.0) / 10.0;
  json["atmosphericPressure"] = round(pres * 10.0) / 10.0;
  json["illuminance"]         = (float)vis;
  json["ir"]                  = (float)ir;

  // NOTA: Como la memoria indica que el núcleo mínimo "puede ser ampliado", 
  // puedes descomentar la siguiente línea si queréis mandar también el gas:
  // json["gas"] = gas;

  String payload;
  serializeJson(json, payload);

  // Diagnóstico por consola (R3)
  Serial.println("--- Enviando Telemetría ---");
  Serial.println(payload);

  // Publicación MQTT (R4)
  mqttClient.publish(TOPIC_TELEMETRY.c_str(), payload.c_str());
}

// ================================================================
// 3. SETUP Y LOOP PRINCIPAL
// ================================================================

void setup() {
  // Unificamos la velocidad del puerto serie a 115200 (estándar en ESP32)
  Serial.begin(115200);
  
  // Inicialización del bus I2C en los pines 8 (SDA) y 9 (SCL) del ESP32-S3
  Wire.begin(8, 9);
  
  // Inicializar LCD
  lcd.begin(16, 2);
  lcd.setRGB(0, 150, 255);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("INICIANDO NODO..");

  // Inicializar Sensores I2C
  bme680.init();
  si1151.Begin();

  // Inicializar Red, Hora NTP y MQTT
  initWiFi();
  iniciarSNTP();
  initMqtt();

  lcd.clear();
}

void loop() {
  // Asegurar que la conexión MQTT sigue activa y procesar mensajes entrantes
  if (!mqttClient.connected()) {
    reconnectMqtt();
  }
  mqttClient.loop();

  // Temporizador no bloqueante (sustituye al delay(2000) original)
  unsigned long now = millis();
  if (now - lastRefresh >= REFRESH_PERIOD) {
    lastRefresh = now;
    procesarYEnviarTelemetria();
  }
}_
Este es el de la practica final

---

## 23 de octubre de 2026

[13:52] **+34 676 61 87 91:** Qué tal iot victor

[13:53] **victor cdia:** Pues un 6

[13:53] **victor cdia:** De lokos

[13:53] **+34 676 61 87 91:** Qué vergüenza

---

## 29 de octubre de 2026

[9:58] **victor cdia:** [Imagen] 1. nos metemos al portal de iot donde tenemos todas las apps
2. abrimos mqtt y conectamos:
host: wss
mqtt.iot.etsisi.upm.es
port 443
3. Nos conectamos al topic: iot/grupo_03/pfa/telemetry
4. Ejecutamos el siguiente codigo

[10:17] **victor cdia:** // Librerías 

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
const String TOPIC_EVENT     = "iot/" + GROUP_NAME + "/pfa/event";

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
  Serial.println("Mensaje recibido en: " + String(topic));
  JsonDocument json;
  deserializeJson(json, payload, length);
  serializeJson(json, Serial);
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
  } else if (gas > 0 && gas < 50000) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
  } else if (pres > 1050.0 || pres < 950.0) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: PRESION"; valorAlerta = String(pres, 1) + " hPa";
  } else if (vis > 2500) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: LUZ VIS"; valorAlerta = String(vis) + " lx";
  } else if (ir > 1800) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: LUZ IR"; valorAlerta = String(ir);
  }

  // Valores intermedios (Amarillo)
  if (nivelAlerta == 0) {
    if (temp > 30.0 || temp < 15.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: TEMPERAT."; valorAlerta = String(temp, 1) + " C";
    } else if (hum > 70.0 || hum < 25.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: HUMEDAD"; valorAlerta = String(hum, 1) + " %";
    } else if (gas > 0 && gas < 100000) {
      nivelAlerta = 1; tituloAlerta = "AVISO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
    } else if (pres > 1030.0 || pres < 980.0) {
      nivelAlerta = 1; tituloAlerta = "AVISO: PRESION"; valorAlerta = String(pres, 1) + " hPa";
    } else if (vis > 1200) {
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

[10:21] **+34 676 61 87 91:** Este programa implementa un nodo sensor IoT sobre un ESP32 que recopila variables ambientales (BME680 y Si1151), las presenta localmente en una pantalla LCD RGB con código de colores según niveles de alerta, y las transmite periódicamente en formato JSON mediante MQTT con marca temporal sincronizada por NTP.

---

### 1. Uso de cada tópico MQTT

El código define tres tópicos bajo el prefijo iot/grupo_03/pfa/:

* *TOPIC_TELEMETRY (iot/grupo_03/pfa/telemetry):*
* *Función:* Canal de salida (publicación).
* *Uso:* En cada iteración del temporizador (cada 2 segundos), la función procesarYEnviarTelemetria() publica aquí el paquete JSON con los datos capturados (temperatura, humedad, presión, luz, coordenadas y timestamp).


* *TOPIC_TEST (iot/grupo_03/pfa/test):*
* *Función:* Canal de entrada (suscripción).
* *Uso:* Al conectarse en reconnectMqtt(), el microcontrolador se suscribe a este tópico (mqttClient.subscribe(...)). Cualquier mensaje entrante es capturado por la función mqttCallback(), la cual lo deserializa e imprime por el puerto serie para verificar la recepción.


* *TOPIC_EVENT (iot/grupo_03/pfa/event):*
* *Función:* *No se utiliza.*
* *Uso:* Se declaró como constante, pero ninguna función del programa publica en él ni se suscribe a él. Suele reservarse en prácticas académicas para enviar alarmas independientes o eventos discretos (por ejemplo, disparar un mensaje cuando nivelAlerta == 2). Si no se va a usar, se puede eliminar.



---

### 2. Explicación detallada de la arquitectura

1. *Arranque e Inicialización (setup):*
* Inicia la comunicación serie a 115200 baudios.
* Configura el bus I2C en pines específicos (SDA = 8, SCL = 9).
* Arranca la pantalla LCD 16x2 en azul claro e inicializa los sensores BME680 y Si115X.
* Conecta al punto de acceso Wi-Fi bloqueando hasta tener IP.
* Sincroniza la hora exacta mediante servidores NTP de la Armada Española (hora.roa.es) con la zona horaria peninsular española.
* Configura el servidor MQTT y establece conexión.


2. *Ciclo principal (loop):*
* Comprueba y recupera la conexión MQTT si se pierde (reconnectMqtt).
* Ejecuta mqttClient.loop() para procesar paquetes entrantes y mantener el keep-alive.
* Utiliza un temporizador no bloqueante basado en millis() con intervalo de 2000 ms (REFRESH_PERIOD) para llamar a procesarYEnviarTelemetria().


3. *Adquisición, Alarmas y Publicación (procesarYEnviarTelemetria):*
* Lee variables físicas: temperatura, humedad, presión (escalada a hPa), resistencia de gas VOC, luz visible e infrarroja.
* Evalúa dos escalones de alerta: *Extremo (nivel 2 / LCD Rojo)* o *Aviso (nivel 1 / LCD Amarillo). Si los valores son normales, la pantalla se ilumina en **Verde (nivel 0)*.
* Construye un documento JSON con ArduinoJson y lo publica en TOPIC_TELEMETRY.



---

### 3. Código redundante, no utilizado o simplificable

1. *Variable sin uso:*
* TOPIC_EVENT nunca se usa.


2. *Doble asignación idéntica en alertas:*
* Las líneas de formato de texto en LCD (snprintf(bufferL1, ...); snprintf(bufferL2, ...);) se repiten exactamente igual tanto en nivelAlerta == 2 como en nivelAlerta == 1. Se pueden unificar.


3. *Lectura no publicada:*
* Se lee float gas = bme680.sensor_result_value.gas; y se evalúa para las alertas del LCD, pero *no se incluye en el JSON de telemetría*. Si no se quiere mandar, está bien; pero si se deseaba monitorizar, faltaba añadir json["gas"] = gas;.


4. *Uso excesivo de objetos String:*
* Variables como tituloAlerta y valorAlerta concatenan strings en memoria dinámica dentro de un bucle rápido. Se pueden simplificar con constantes const char* o escribiendo directamente con snprintf.


5. *Casteo innecesario:*
* En (float)vis y (float)ir dentro del JSON: ArduinoJson maneja enteros sin necesidad de convertirlos a coma flotante.



---

### 4. Código optimizado y simplificado

A continuación se muestra el código limpio, eliminando elementos no utilizados y optimizando el formateo del LCD:

cpp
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

const char* MQTT_HOST     = "mqtt.iot.etsisi.upm.es";
const uint16_t MQTT_PORT  = 1883;
const char* GROUP_NAME    = "grupo_03";

// Coordenadas
const float LATITUDE  = 40.416775;
const float LONGITUDE = -3.703790;

// Tópicos MQTT (se elimina TOPIC_EVENT por no usarse)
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
  Serial.println("Hora sincronizada");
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
  Serial.print("Mensaje en: ");
  Serial.println(topic);
  JsonDocument json;
  deserializeJson(json, payload, length);
  serializeJson(json, Serial);
  Serial.println();
}

void reconnectMqtt() {
  while (!mqttClient.connected()) {
    Serial.println("Conectando a MQTT...");
    if (mqttClient.connect(GROUP_NAME)) {
      Serial.println("Conectado a MQTT");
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
  reconnectMqtt();
}

void procesarYEnviarTelemetria() {
  bme680.read_sensor_data();
  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0;
  float gas  = bme680.sensor_result_value.gas;

  uint16_t ir  = si1151.ReadIR();
  uint16_t vis = si1151.ReadVisible();

  int nivelAlerta = 0;
  char bufferL1[17] = "ESTADO: NORMAL";
  char bufferL2[17];

  // Comprobación de Extremos (Nivel 2)
  if (temp > 38.0 || temp < 5.0) {
    nivelAlerta = 2; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: TEMP"); snprintf(bufferL2, sizeof(bufferL2), "%.1f C", temp);
  } else if (hum > 85.0 || hum < 15.0) {
    nivelAlerta = 2; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: HUMEDAD"); snprintf(bufferL2, sizeof(bufferL2), "%.1f %%", hum);
  } else if (gas > 0 && gas < 50000) {
    nivelAlerta = 2; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: GAS VOC"); snprintf(bufferL2, sizeof(bufferL2), "%d Ohm", (int)gas);
  } else if (pres > 1050.0 || pres < 950.0) {
    nivelAlerta = 2; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: PRESION"); snprintf(bufferL2, sizeof(bufferL2), "%.1f hPa", pres);
  } else if (vis > 2500) {
    nivelAlerta = 2; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: LUZ VIS"); snprintf(bufferL2, sizeof(bufferL2), "%u lx", vis);
  } else if (ir > 1800) {
    nivelAlerta = 2; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: LUZ IR"); snprintf(bufferL2, sizeof(bufferL2), "%u", ir);
  }
  // Comprobación de Avisos (Nivel 1)
  else if (temp > 30.0 || temp < 15.0) {
    nivelAlerta = 1; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: TEMPERAT."); snprintf(bufferL2, sizeof(bufferL2), "%.1f C", temp);
  } else if (hum > 70.0 || hum < 25.0) {
    nivelAlerta = 1; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: HUMEDAD"); snprintf(bufferL2, sizeof(bufferL2), "%.1f %%", hum);
  } else if (gas > 0 && gas < 100000) {
    nivelAlerta = 1; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: GAS VOC"); snprintf(bufferL2, sizeof(bufferL2), "%d Ohm", (int)gas);
  } else if (pres > 1030.0 || pres < 980.0) {
    nivelAlerta = 1; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: PRESION"); snprintf(bufferL2, sizeof(bufferL2), "%.1f hPa", pres);
  } else if (vis > 1200) {
    nivelAlerta = 1; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: LUZ VIS"); snprintf(bufferL2, sizeof(bufferL2), "%u lx", vis);
  } else if (ir > 900) {
    nivelAlerta = 1; snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: LUZ IR"); snprintf(bufferL2, sizeof(bufferL2), "%u", ir);
  } else {
    snprintf(bufferL2, sizeof(bufferL2), "T:%.1fC H:%.0f%%", temp, hum);
  }

  // Actualización de color LCD
  if (nivelAlerta == 2)      lcd.setRGB(255, 0, 0);     // Rojo
  else if (nivelAlerta == 1) lcd.setRGB(255, 180, 0);   // Amarillo
  else                       lcd.setRGB(0, 255, 0);     // Verde

  lcd.setCursor(0, 0);
  lcd.print(bufferL1);
  lcd.setCursor(0, 1);
  lcd.print(bufferL2);

  // JSON y Publicación
  JsonDocument json;
  json["device_id"]           = GROUP_NAME;
  json["timestamp"]           = getIsoTime();
  json["latitude"]            = LATITUDE;
  json["longitude"]           = LONGITUDE;
  json["temperature"]         = round(temp * 10.0) / 10.0;
  json["humidity"]            = round(hum * 10.0) / 10.0;
  json["atmosphericPressure"] = round(pres * 10.0) / 10.0;
  json["illuminance"]         = vis;
  json["ir"]                  = ir;

  String payload;
  serializeJson(json, payload);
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
    procesarYEnviarTelemetria();
  }
}



[10:43] **victor cdia:** // Librerías 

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
  } else if (gas > 0 && gas < 50000) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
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
    } else if (gas > 500 && gas < 100000) {
      nivelAlerta = 1; tituloAlerta = "AVISO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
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

[15:35] **+34 609 58 28 74:** no es un bulo lo q has dicho victor

[15:35] **+34 609 58 28 74:** me ha llegado por otro lado a mi tb jajajajajaj

[15:38] **victor cdia:** Yo seguiré pensando que si

[15:39] **victor cdia:** O sino que vengan a por mi

[15:39] **+34 609 58 28 74:**
> _victor cdia: Yo seguiré pensando que si_
te pilla lejos

---

## 5 de noviembre de 2026

[10:08] **+34 676 61 87 91:** Sanru y Miguel

[10:08] **+34 676 61 87 91:** Os vais a cagar

[10:08] **+34 676 61 87 91:** Nada que ver

[10:09] **+34 676 61 87 91:** Grafana y bases de datos

[10:19] **victor cdia:** #include <Arduino.h>
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>



const char* WIFI_SSID     = "SBC";       
const char* WIFI_PASSWORD = "SBCwifi$";  

const char* MQTT_HOST     = "mqtt.iot.etsisi.upm.es";        // Dominio del broker MQTT
const uint16_t MQTT_PORT  = 1883;                            // Puerto MQTT 
const String GROUP_NAME   = "grupo_03";         


const String TOPIC_TELEMETRY = "iot/" + GROUP_NAME + "/pfa/telemetry";
const String TOPIC_TEST      = "iot/" + GROUP_NAME + "/pfa/test";


// Definimos variables de red
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);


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

void leerDistancia() {
  // put your main code here, to run repeatedly:
  digitalWrite(4, LOW);
  delay(2);
  digitalWrite(4, HIGH);
  delay(10);
  digitalWrite(4, LOW);

  long time = pulseIn(5,HIGH);
  float dist = 0.0343*time/2;

  Serial.print("Distancia: ");
  Serial.println(dist);

    // Creación del JSON y publicación MQTT 
  JsonDocument json;

  json["Distancia"]           = dist;


  String payload;
  serializeJson(json, payload);

  Serial.println("");
  Serial.println("Enviando Telemetría");
  Serial.println(payload);

  // Publicación MQTT
  mqttClient.publish(TOPIC_TELEMETRY.c_str(), payload.c_str());
}


void setup() {
  
  Serial.begin(115200);
  
  Wire.begin(8, 9);
  

  // Inicializar Red, Hora y MQTT
  initWiFi();
  initMqtt();


  pinMode(4, OUTPUT);
  pinMode(5,INPUT);
}


void loop() {
  
  if (!mqttClient.connected()) {
    reconnectMqtt();
  }
  mqttClient.loop();

  leerDistancia();

  
}

[10:33] **+34 659 60 06 35:** Lo habéis hecho al final?

[10:33] **+34 609 58 28 74:** si

[10:33] **victor cdia:** Si y to chungo

[10:33] **+34 609 58 28 74:**
> _victor cdia: Si y to chungo_
bueno tú otro 6

[10:33] **+34 609 58 28 74:** hijo puta

[10:35] **+34 659 60 06 35:** Podría haber ido hoy la vd, pero pensaba que no sé iba a hacer

[10:35] **+34 659 60 06 35:** Porque no va a cambiar mucho mi nota hacerlo hoy o la semana que viene

[10:38] **victor cdia:** #include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <rgb_lcd.h>

int TRIG = 4;
int ECHO = 5;

rgb_lcd lcd;
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

float limiteRojo = 10.0;
float limiteAmbar = 25.0;

float leerDistancia() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long time = pulseIn(ECHO, HIGH);
  float distancia = (time * 0.0343) / 2;
  return distancia;
}

void mqttCallback(char* topic, uint8_t* payload, unsigned int length) {
  JsonDocument doc;
  deserializeJson(doc, payload, length);

  if (doc["limite"] != nullptr) {
    limiteRojo = doc["limite"];
  }
}

void conectarMQTT() {
  while (!mqttClient.connected()) {
    Serial.println("Conectándose al broker MQTT");
    if (mqttClient.connect("grupo_03")) {
      Serial.println("Conectado al broker de MQTT");
      mqttClient.subscribe("iot/grupo_03/control");
    } else {
      Serial.print("Fallo conexión MQTT, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" Reintentando en 2 segundos");
      delay(1000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Wire.begin(8, 9);
  lcd.begin(16, 2);

  WiFi.begin("SBC", "SBCwifi$");
  Serial.println("Conectándose a la red Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
  }
  Serial.println("Conectado al Wifi");
  Serial.println("IP address: " + WiFi.localIP().toString());

  mqttClient.setServer("mqtt.iot.etsisi.upm.es", 1883);
  mqttClient.setCallback(mqttCallback);
}

void loop() {
  if (!mqttClient.connected()) {
    conectarMQTT();
  }
  mqttClient.loop();

  String color = "hum";
  float dist = leerDistancia();
  Serial.println(dist);

  if (dist < limiteRojo) {
    color = "temp";
    rgbLedWrite(38, 255, 0, 0);
    lcd.setRGB(255, 0, 0);
  } else if (dist < limiteAmbar) {
    color = "pres";
    rgbLedWrite(38, 255, 180, 0);
    lcd.setRGB(255, 180, 0);
  } else {
    color = "hum";
    rgbLedWrite(38, 0, 255, 0);
    lcd.setRGB(0, 255, 0);
  }

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Semaforo: " + color);
  lcd.setCursor(0, 1);
  lcd.print("Dist: " + String(dist, 1) + " cm");

  JsonDocument doc;
  doc["device_id"] = "grupo_03";
  doc["dato1"] = dist;
  doc["dato"] = color;

  String textoJson;
  serializeJson(doc, textoJson);
  mqttClient.publish("iot/grupo_03/pfa/telemetry", textoJson.c_str());

  Serial.println(textoJson);
  delay(500);
}

[10:38] **victor cdia:** [Imagen] 1. nos metemos al portal de iot donde tenemos todas las apps
2. abrimos mqtt y conectamos:
host: wss
mqtt.iot.etsisi.upm.es
port 443
3. Nos conectamos al topic: iot/grupo_03/pfa/telemetry
4. Ejecutamos el siguiente codigo

---

## 12 de noviembre de 2026

[9:15] **+34 659 60 06 35:** Estáis en el otro aula alguien? @all ?

[9:16] **+34 609 58 28 74:**
> _+34 659 60 06 35: Estáis en el otro aula alguien? @all ?_
estoy yo si

[9:16] **+34 659 60 06 35:** Puta linea 6

[9:16] **+34 659 60 06 35:** Estoy yendo

[9:17] **+34 659 60 06 35:** Has visto que son los mismos componentes que la otra vez?

[9:17] **+34 659 60 06 35:** Tenemos algo de código de eso?

[9:17] **+34 609 58 28 74:** si

[9:18] **+34 609 58 28 74:** no tengo nada bro

[9:19] **+34 609 58 28 74:** vente

[9:19] **+34 609 58 28 74:** q igual tengo algo

[9:19] **+34 659 60 06 35:** Cuando al bus le apetezca

[9:19] **+34 659 60 06 35:** Estos 3 están en el examen?

[9:20] **+34 609 58 28 74:** si

---

## 26 de noviembre de 2026

[9:36] **victor cdia:** [Imagen]

[9:46] **victor cdia:** [Imagen]

[9:52] **victor cdia:** [Imagen]

[10:04] **victor cdia:** [Imagen]

[10:04] **victor cdia:** [Imagen]

[10:04] **victor cdia:** [Imagen]

[10:04] **victor cdia:** [Imagen]

[10:11] **+34 676 61 87 91:** INSERT INTO telemetries (
    timestamp, device_id, latitude, longitude,
    temperature, humidity, atmospheric_pressure,
    illuminance, ir
) VALUES (
    {data.timestamp}, {data.device_id}, {data.latitude}, {data.longitude},
    {data.temperature}, {data.humidity}, {data.atmosphericPressure},
    {data.illuminance}, {data.ir}
);

[10:15] **victor cdia:** [Imagen]

[10:15] **victor cdia:** [Imagen]

[10:16] **victor cdia:** [Imagen]

[10:16] **victor cdia:** [Imagen]

[10:25] **victor cdia:** CREATE TABLE "public"."telemetries" ( 
  "id" SERIAL,
  "timestamp" TIMESTAMPTZ NOT NULL DEFAULT (CURRENT_TIMESTAMP AT TIME ZONE 'Europe/Madrid')  ,
  "device_id" TEXT NULL,
  "latitude" DOUBLE PRECISION NULL,
  "longitude" DOUBLE PRECISION NULL,
  "temperature" DOUBLE PRECISION NULL,
  "humidity" DOUBLE PRECISION NULL,
  "atmospheric_pressure" DOUBLE PRECISION NULL,
  "illuminance" DOUBLE PRECISION NULL,
  "ir" DOUBLE PRECISION NULL,
  "state" TEXT NULL,
  "reason" TEXT NULL,
  CONSTRAINT "PK_telemetries" PRIMARY KEY ("id")
);

[10:29] **victor cdia:** [Documento] [IoT] GM 03.json

[10:30] **victor cdia:** [Imagen]

[10:30] **victor cdia:** [Imagen]

[10:39] **+34 676 61 87 91:** SELECT timestamp, temperature
FROM telemetries
WHERE timestamp BETWEEN $_timeFrom()::timestamptz AND $_timeTo()::timestamptz
ORDER BY timestamp DESC
LIMIT 60;

[10:42] **victor cdia:** interpolation failed: unknown macro "_timeFrom"

[10:43] **+34 676 61 87 91:** SELECT timestamp, temperature
FROM telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 60;

[10:47] **victor cdia:** http://grafana.iot.etsisi.upm.es/dashboard/snapshot/NDyTm0BWXGM4qGTYCcIIXgRAWyOWtDSJ

---

## 29 de noviembre de 2026

[23:12] **+34 609 58 28 74:** https://www.instagram.com/reel/DgVJm3EJ2B-/?gwpx=bjQ2YXNiOGRnY29s

[23:13] **+34 609 58 28 74:** hasta en el reels me sales

[23:13] **+34 609 58 28 74:** menudo vendehumo jajajajajaj

[23:16] **victor cdia:** No, si quieres le hablo de transformers y tal

[23:16] **victor cdia:** Jajaja

[23:16] **victor cdia:**
> _+34 609 58 28 74: menudo vendehumo jajajajajaj_
(completamente)

---

## 3 de diciembre de 2026

[8:49] **Tú:** chavales, no me da tiempo a llegar

[8:49] **Tú:** me pongo con el documento este y me decís si necesitais algoo

[9:04] **+34 659 60 06 35:** Okey

[9:04] **+34 659 60 06 35:** @victor cdia y @~Dani venís?

[9:11] **victor cdia:** [Sticker]

[9:19] **+34 676 61 87 91:** https://share.gemini.google/0awVjKzhCC4m

[9:23] **victor cdia:** // Librerías 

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
  } else if (gas > 0 && gas < 50000) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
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
    } else if (gas > 500 && gas < 100000) {
      nivelAlerta = 1; tituloAlerta = "AVISO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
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

[9:40] **+34 676 61 87 91:** SELECT timestamp, latitude, longitude, device_id
FROM telemetries
WHERE $__timeFilter(timestamp)
ORDER BY timestamp DESC
LIMIT 1;

[9:47] **victor cdia:** {
  "__inputs": [
    {
      "name": "DS_POSTGRESQL",
      "label": "PostgreSQL",
      "description": "Base de datos PostgreSQL / TimescaleDB del grupo 03",
      "type": "datasource",
      "pluginId": "postgres",
      "pluginName": "PostgreSQL"
    }
  ],
  "__requires": [
    {
      "type": "grafana",
      "id": "grafana",
      "name": "Grafana",
      "version": "10.0.0"
    },
    {
      "type": "datasource",
      "id": "postgres",
      "name": "PostgreSQL",
      "version": "1.0.0"
    }
  ],
  "annotations": {
    "list": []
  },
  "description": "Centro de monitorización ambiental forestal - Grupo 03 (ESP32-S3 + TimescaleDB)",
  "editable": true,
  "fiscalYearStartMonth": 0,
  "graphTooltip": 1,
  "id": null,
  "links": [],
  "liveNow": false,
  "panels": [
    {
      "collapsed": false,
      "gridPos": { "h": 1, "w": 24, "x": 0, "y": 0 },
      "id": 100,
      "title": "Estado Actual del Puesto de Observación",
      "type": "row"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "mappings": [
            {
              "options": {
                "NORMAL": { "color": "green", "index": 0, "text": "NORMAL" },
                "PRECAUCION": { "color": "orange", "index": 1, "text": "PRECAUCIÓN" },
                "ALERTA": { "color": "red", "index": 2, "text": "ALERTA" },
                "SIN ESTADO": { "color": "blue", "index": 3, "text": "PENDIENTE RETO 4" }
              },
              "type": "value"
            }
          ],
          "thresholds": {
            "mode": "absolute",
            "steps": [{ "color": "blue", "value": null }]
          }
        },
        "overrides": []
      },
      "gridPos": { "h": 5, "w": 6, "x": 0, "y": 1 },
      "id": 1,
      "options": {
        "colorMode": "background",
        "graphMode": "none",
        "justifyMode": "center",
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^Estado$/",
          "values": false
        },
        "textMode": "value"
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT COALESCE(state, 'SIN ESTADO') AS \"Estado\" FROM telemetries WHERE $__timeFilter(timestamp) ORDER BY timestamp DESC LIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Estado del Puesto (grupo_03)",
      "type": "stat"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "decimals": 1,
          "max": 50,
          "min": 0,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "red", "value": null },
              { "color": "orange", "value": 5 },
              { "color": "green", "value": 10 },
              { "color": "orange", "value": 30 },
              { "color": "red", "value": 38 }
            ]
          },
          "unit": "celsius"
        },
        "overrides": []
      },
      "gridPos": { "h": 5, "w": 4, "x": 6, "y": 1 },
      "id": 2,
      "options": {
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^Temperatura$/",
          "values": false
        },
        "showThresholdLabels": false,
        "showThresholdMarkers": true
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, temperature AS \"Temperatura\" FROM telemetries WHERE $__timeFilter(timestamp) ORDER BY timestamp DESC LIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Temperatura Actual",
      "type": "gauge"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "decimals": 1,
          "max": 100,
          "min": 0,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "red", "value": null },
              { "color": "orange", "value": 15 },
              { "color": "green", "value": 25 },
              { "color": "orange", "value": 70 },
              { "color": "red", "value": 85 }
            ]
          },
          "unit": "percent"
        },
        "overrides": []
      },
      "gridPos": { "h": 5, "w": 4, "x": 10, "y": 1 },
      "id": 3,
      "options": {
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^Humedad$/",
          "values": false
        },
        "showThresholdLabels": false,
        "showThresholdMarkers": true
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, humidity AS \"Humedad\" FROM telemetries WHERE $__timeFilter(timestamp) ORDER BY timestamp DESC LIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Humedad Relativa",
      "type": "gauge"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "decimals": 1,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "red", "value": null },
              { "color": "orange", "value": 500 },
              { "color": "green", "value": 700 },
              { "color": "orange", "value": 1200 },
              { "color": "red", "value": 1500 }
            ]
          },
          "unit": "pressurehpa"
        },
        "overrides": []
      },
      "gridPos": { "h": 5, "w": 4, "x": 14, "y": 1 },
      "id": 4,
      "options": {
        "colorMode": "value",
        "graphMode": "area",
        "justifyMode": "center",
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^Presión$/",
          "values": false
        },
        "textMode": "value"
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, atmospheric_pressure AS \"Presión\" FROM telemetries WHERE $__timeFilter(timestamp) ORDER BY timestamp DESC LIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Presión Atmosférica",
      "type": "stat"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "decimals": 0,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "green", "value": null },
              { "color": "orange", "value": 1000 },
              { "color": "red", "value": 2000 }
            ]
          },
          "unit": "lux"
        },
        "overrides": []
      },
      "gridPos": { "h": 5, "w": 3, "x": 18, "y": 1 },
      "id": 5,
      "options": {
        "colorMode": "value",
        "graphMode": "none",
        "justifyMode": "center",
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^Iluminancia$/",
          "values": false
        },
        "textMode": "value"
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, illuminance AS \"Iluminancia\" FROM telemetries WHERE $__timeFilter(timestamp) ORDER BY timestamp DESC LIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Luz Visible",
      "type": "stat"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "decimals": 0,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "green", "value": null },
              { "color": "orange", "value": 900 },
              { "color": "red", "value": 12500 }
            ]
          },
          "unit": "short"
        },
        "overrides": []
      },
      "gridPos": { "h": 5, "w": 3, "x": 21, "y": 1 },
      "id": 6,
      "options": {
        "colorMode": "value",
        "graphMode": "none",
        "justifyMode": "center",
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^IR$/",
          "values": false
        },
        "textMode": "value"
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, ir AS \"IR\" FROM telemetries WHERE $__timeFilter(timestamp) ORDER BY timestamp DESC LIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Radiación IR",
      "type": "stat"
    },
    {
      "collapsed": false,
      "gridPos": { "h": 1, "w": 24, "x": 0, "y": 6 },
      "id": 101,
      "title": "Evolución de Riesgo Térmico y Geolocalización",
      "type": "row"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "custom": {
            "drawStyle": "line",
            "fillOpacity": 12,
            "lineInterpolation": "smooth",
            "lineWidth": 2,
            "pointSize": 4,
            "showPoints": "auto"
          }
        },
        "overrides": [
          {
            "matcher": { "id": "byName", "options": "Temperatura" },
            "properties": [
              { "id": "unit", "value": "celsius" },
              { "id": "color", "value": { "fixedColor": "orange", "mode": "fixed" } },
              { "id": "custom.axisPlacement", "value": "left" },
              { "id": "custom.axisLabel", "value": "Temperatura (°C)" }
            ]
          },
          {
            "matcher": { "id": "byName", "options": "Humedad" },
            "properties": [
              { "id": "unit", "value": "percent" },
              { "id": "color", "value": { "fixedColor": "blue", "mode": "fixed" } },
              { "id": "custom.axisPlacement", "value": "right" },
              { "id": "custom.axisLabel", "value": "Humedad (%)" }
            ]
          }
        ]
      },
      "gridPos": { "h": 9, "w": 16, "x": 0, "y": 7 },
      "id": 7,
      "options": {
        "legend": { "calcs": ["min", "mean", "max", "lastNotNull"], "displayMode": "table", "placement": "bottom" },
        "tooltip": { "mode": "multi", "sort": "none" }
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "time_series",
          "rawQuery": true,
          "rawSql": "SELECT * FROM (SELECT timestamp AS \"time\", temperature AS \"Temperatura\", humidity AS \"Humedad\" FROM telemetries WHERE $__timeFilter(timestamp) ORDER BY timestamp DESC LIMIT 60) sub ORDER BY \"time\" ASC;",
          "refId": "A"
        }
      ],
      "title": "Histórico de Temperatura y Humedad (últimos 60 registros)",
      "type": "timeseries"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "fixed", "fixedColor": "green" }
        },
        "overrides": []
      },
      "gridPos": { "h": 9, "w": 8, "x": 16, "y": 7 },
      "id": 8,
      "options": {
        "basemap": { "name": "Layer 0", "type": "default" },
        "controls": { "mouseWheelZoom": true, "showAttribution": true, "showScale": true, "showZoom": true },
        "layers": [
          {
            "config": {
              "showLegend": true,
              "style": {
                "color": { "fixed": "green" },
                "opacity": 0.9,
                "size": { "fixed": 9 },
                "symbol": { "fixed": "img/icons/marker/circle.svg", "mode": "fixed" }
              }
            },
            "location": {
              "latitude": "latitude",
              "longitude": "longitude",
              "mode": "coords"
            },
            "name": "Puesto Forestal",
            "tooltip": true,
            "type": "markers"
          }
        ],
        "tooltip": { "mode": "details" },
        "view": { "allLayers": true, "id": "coords", "lat": 40.416775, "lon": -3.70379, "zoom": 13 }
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, device_id, latitude, longitude, temperature, humidity, COALESCE(state, 'SIN ESTADO') AS state FROM telemetries WHERE $__timeFilter(timestamp) ORDER BY timestamp DESC LIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Ubicación del Nodo Forestal",
      "type": "geomap"
    },
    {
      "collapsed": false,
      "gridPos": { "h": 1, "w": 24, "x": 0, "y": 16 },
      "id": 102,
      "title": "Presión Atmosférica y Radiación Lumínica",
      "type": "row"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "fixedColor": "purple", "mode": "fixed" },
          "custom": {
            "drawStyle": "line",
            "fillOpacity": 15,
            "lineInterpolation": "smooth",
            "lineWidth": 2,
            "showPoints": "auto"
          },
          "unit": "pressurehpa"
        },
        "overrides": []
      },
      "gridPos": { "h": 8, "w": 12, "x": 0, "y": 17 },
      "id": 9,
      "options": {
        "legend": { "calcs": ["min", "mean", "max"], "displayMode": "table", "placement": "bottom" },
        "tooltip": { "mode": "single", "sort": "none" }
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "time_series",
          "rawQuery": true,
          "rawSql": "SELECT * FROM (SELECT timestamp AS \"time\", atmospheric_pressure AS \"Presión\" FROM telemetries WHERE $__timeFilter(timestamp) ORDER BY timestamp DESC LIMIT 60) sub ORDER BY \"time\" ASC;",
          "refId": "A"
        }
      ],
      "title": "Evolución de la Presión Atmosférica",
      "type": "timeseries"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "custom": {
            "drawStyle": "line",
            "fillOpacity": 12,
            "lineInterpolation": "smooth",
            "lineWidth": 2,
            "showPoints": "auto"
          }
        },
        "overrides": [
          {
            "matcher": { "id": "byName", "options": "Luz Visible" },
            "properties": [
              { "id": "unit", "value": "lux" },
              { "id": "color", "value": { "fixedColor": "yellow", "mode": "fixed" } },
              { "id": "custom.axisPlacement", "value": "left" },
              { "id": "custom.axisLabel", "value": "Luz Visible (lux)" }
            ]
          },
          {
            "matcher": { "id": "byName", "options": "Infrarrojo (IR)" },
            "properties": [
              { "id": "unit", "value": "short" },
              { "id": "color", "value": { "fixedColor": "red", "mode": "fixed" } },
              { "id": "custom.axisPlacement", "value": "right" },
              { "id": "custom.axisLabel", "value": "IR" }
            ]
          }
        ]
      },
      "gridPos": { "h": 8, "w": 12, "x": 12, "y": 17 },
      "id": 10,
      "options": {
        "legend": { "calcs": ["min", "mean", "max"], "displayMode": "table", "placement": "bottom" },
        "tooltip": { "mode": "multi", "sort": "none" }
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "time_series",
          "rawQuery": true,
          "rawSql": "SELECT * FROM (SELECT timestamp AS \"time\", illuminance AS \"Luz Visible\", ir AS \"Infrarrojo (IR)\" FROM telemetries WHERE $__timeFilter(timestamp) ORDER BY timestamp DESC LIMIT 60) sub ORDER BY \"time\" ASC;",
          "refId": "A"
        }
      ],
      "title": "Radiación Lumínica: Luz Visible e Infrarrojo",
      "type": "timeseries"
    },
    {
      "collapsed": false,
      "gridPos": { "h": 1, "w": 24, "x": 0, "y": 25 },
      "id": 103,
      "title": "Registro Reciente de Telemetría",
      "type": "row"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "custom": { "align": "auto", "filterable": false }
        },
        "overrides": [
          {
            "matcher": { "id": "byName", "options": "Temperatura" },
            "properties": [{ "id": "unit", "value": "celsius" }]
          },
          {
            "matcher": { "id": "byName", "options": "Humedad" },
            "properties": [{ "id": "unit", "value": "percent" }]
          },
          {
            "matcher": { "id": "byName", "options": "Presión" },
            "properties": [{ "id": "unit", "value": "pressurehpa" }]
          },
          {
            "matcher": { "id": "byName", "options": "Luz" },
            "properties": [{ "id": "unit", "value": "lux" }]
          }
        ]
      },
      "gridPos": { "h": 8, "w": 24, "x": 0, "y": 26 },
      "id": 11,
      "options": {
        "showHeader": true
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp AS \"Fecha y Hora\", device_id AS \"Nodo\", temperature AS \"Temperatura\", humidity AS \"Humedad\", atmospheric_pressure AS \"Presión\", illuminance AS \"Luz\", ir AS \"IR\", COALESCE(state, '-') AS \"Estado\", COALESCE(reason, '-') AS \"Motivo\" FROM telemetries WHERE $__timeFilter(timestamp) ORDER BY timestamp DESC LIMIT 15;",
          "refId": "A"
        }
      ],
      "title": "Últimas 15 Lecturas Recibidas",
      "type": "table"
    }
  ],
  "refresh": "5s",
  "schemaVersion": 38,
  "style": "dark",
  "tags": ["iot", "grupo_03", "forestal", "pfa"],
  "templating": { "list": [] },
  "time": { "from": "now-15m", "to": "now" },
  "timepicker": {
    "refresh_intervals": ["1s", "5s", "10s", "30s", "1m", "5m", "15m", "30m", "1h", "2h", "1d"]
  },
  "timezone": "Europe/Madrid",
  "title": "Vigilancia Ambiental Forestal - Grupo 03",
  "weekStart": "monday"
}

[9:51] **+34 676 61 87 91:** {
  "__inputs": [
    {
      "name": "DS_POSTGRESQL",
      "label": "PostgreSQL",
      "description": "Base de datos TimescaleDB / PostgreSQL del grupo_03",
      "type": "datasource",
      "pluginId": "grafana-postgresql-datasource",
      "pluginName": "PostgreSQL"
    }
  ],
  "__requires": [
    {
      "type": "grafana",
      "id": "grafana",
      "name": "Grafana",
      "version": "11.0.0"
    },
    {
      "type": "datasource",
      "id": "grafana-postgresql-datasource",
      "name": "PostgreSQL",
      "version": "1.0.0"
    }
  ],
  "annotations": {
    "list": [
      {
        "builtIn": 1,
        "datasource": {
          "type": "grafana",
          "uid": "-- Grafana --"
        },
        "enable": true,
        "hide": true,
        "iconColor": "rgba(0, 211, 255, 1)",
        "name": "Annotations & Alerts",
        "type": "dashboard"
      }
    ]
  },
  "description": "Centro de monitorización ambiental forestal - Nodo grupo_03 (ESP32-S3 + BME680 + Sunlight Sensor)",
  "editable": true,
  "fiscalYearStartMonth": 0,
  "graphTooltip": 1,
  "id": null,
  "links": [],
  "panels": [
    {
      "datasource": {
        "type": "grafana-postgresql-datasource",
        "uid": "${DS_POSTGRESQL}"
      },
      "fieldConfig": {
        "defaults": {
          "color": {
            "mode": "thresholds"
          },
          "decimals": 1,
          "mappings": [],
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "blue", "value": null },
              { "color": "yellow", "value": 5 },
              { "color": "green", "value": 10 },
              { "color": "yellow", "value": 30 },
              { "color": "red", "value": 38 }
            ]
          },
          "unit": "celsius"
        },
        "overrides": []
      },
      "gridPos": { "h": 5, "w": 4, "x": 0, "y": 0 },
      "id": 1,
      "options": {
        "colorMode": "background",
        "graphMode": "area",
        "justifyMode": "auto",
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^temperature$/",
          "values": false
        },
        "textMode": "auto"
      },
      "targets": [
        {
          "datasource": {
            "type": "grafana-postgresql-datasource",
            "uid": "${DS_POSTGRESQL}"
          },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, temperature\nFROM telemetries\nWHERE $__timeFilter(timestamp)\nORDER BY timestamp DESC\nLIMIT 60;",
          "refId": "A"
        }
      ],
      "title": "Temperatura Actual",
      "type": "stat"
    },
    {
      "datasource": {
        "type": "grafana-postgresql-datasource",
        "uid": "${DS_POSTGRESQL}"
      },
      "fieldConfig": {
        "defaults": {
          "color": {
            "mode": "thresholds"
          },
          "decimals": 1,
          "mappings": [],
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "red", "value": null },
              { "color": "yellow", "value": 15 },
              { "color": "green", "value": 25 },
              { "color": "yellow", "value": 70 },
              { "color": "red", "value": 85 }
            ]
          },
          "unit": "percent"
        },
        "overrides": []
      },
      "gridPos": { "h": 5, "w": 4, "x": 4, "y": 0 },
      "id": 2,
      "options": {
        "colorMode": "background",
        "graphMode": "area",
        "justifyMode": "auto",
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^humidity$/",
          "values": false
        },
        "textMode": "auto"
      },
      "targets": [
        {
          "datasource": {
            "type": "grafana-postgresql-datasource",
            "uid": "${DS_POSTGRESQL}"
          },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, humidity\nFROM telemetries\nWHERE $__timeFilter(timestamp)\nORDER BY timestamp DESC\nLIMIT 60;",
          "refId": "A"
        }
      ],
      "title": "Humedad Actual",
      "type": "stat"
    },
    {
      "datasource": {
        "type": "grafana-postgresql-datasource",
        "uid": "${DS_POSTGRESQL}"
      },
      "fieldConfig": {
        "defaults": {
          "color": {
            "mode": "thresholds"
          },
          "decimals": 1,
          "mappings": [],
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "red", "value": null },
              { "color": "yellow", "value": 500 },
              { "color": "green", "value": 700 },
              { "color": "yellow", "value": 1200 },
              { "color": "red", "value": 1500 }
            ]
          },
          "unit": "pressurehpa"
        },
        "overrides": []
      },
      "gridPos": { "h": 5, "w": 4, "x": 8, "y": 0 },
      "id": 3,
      "options": {
        "colorMode": "value",
        "graphMode": "area",
        "justifyMode": "auto",
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^atmospheric_pressure$/",
          "values": false
        },
        "textMode": "auto"
      },
      "targets": [
        {
          "datasource": {
            "type": "grafana-postgresql-datasource",
            "uid": "${DS_POSTGRESQL}"
          },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, atmospheric_pressure\nFROM telemetries\nWHERE $__timeFilter(timestamp)\nORDER BY timestamp DESC\nLIMIT 60;",
          "refId": "A"
        }
      ],
      "title": "Presión Atmosférica",
      "type": "stat"
    },
    {
      "datasource": {
        "type": "grafana-postgresql-datasource",
        "uid": "${DS_POSTGRESQL}"
      },
      "description": "Fórmula: I = (H/20) + ((27 - T)/10). Menor valor indica mayor peligro de incendio (<2.0 Extremo, 2.0-2.5 Alto, 2.5-4.0 Moderado, >4.0 Bajo).",
      "fieldConfig": {
        "defaults": {
          "color": {
            "mode": "thresholds"
          },
          "decimals": 2,
          "mappings": [],
          "max": 6,
          "min": 0,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "red", "value": null },
              { "color": "orange", "value": 2 },
              { "color": "yellow", "value": 2.5 },
              { "color": "green", "value": 4 }
            ]
          },
          "unit": "none"
        },
        "overrides": []
      },
      "gridPos": { "h": 5, "w": 5, "x": 12, "y": 0 },
      "id": 4,
      "options": {
        "minVizHeight": 75,
        "minVizWidth": 75,
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^indice_angstrom$/",
          "values": false
        },
        "showThresholdLabels": true,
        "showThresholdMarkers": true
      },
      "targets": [
        {
          "datasource": {
            "type": "grafana-postgresql-datasource",
            "uid": "${DS_POSTGRESQL}"
          },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT\n  timestamp,\n  ROUND(((humidity / 20.0) + ((27.0 - temperature) / 10.0))::numeric, 2) AS indice_angstrom\nFROM telemetries\nWHERE $__timeFilter(timestamp)\nORDER BY timestamp DESC\nLIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Índice Riesgo Angström",
      "type": "gauge"
    },
    {
      "datasource": {
        "type": "grafana-postgresql-datasource",
        "uid": "${DS_POSTGRESQL}"
      },
      "fieldConfig": {
        "defaults": {
          "color": {
            "mode": "thresholds"
          },
          "decimals": 1,
          "mappings": [],
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "text", "value": null }
            ]
          }
        },
        "overrides": [
          {
            "matcher": { "id": "byName", "options": "Temp Máx" },
            "properties": [{ "id": "unit", "value": "celsius" }]
          },
          {
            "matcher": { "id": "byName", "options": "Temp Media" },
            "properties": [{ "id": "unit", "value": "celsius" }]
          },
          {
            "matcher": { "id": "byName", "options": "Hum Mín" },
            "properties": [{ "id": "unit", "value": "percent" }]
          },
          {
            "matcher": { "id": "byName", "options": "Pres Media" },
            "properties": [{ "id": "unit", "value": "pressurehpa" }]
          }
        ]
      },
      "gridPos": { "h": 5, "w": 7, "x": 17, "y": 0 },
      "id": 5,
      "options": {
        "colorMode": "value",
        "graphMode": "none",
        "justifyMode": "center",
        "orientation": "horizontal",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "",
          "values": false
        },
        "textMode": "auto"
      },
      "targets": [
        {
          "datasource": {
            "type": "grafana-postgresql-datasource",
            "uid": "${DS_POSTGRESQL}"
          },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT\n  ROUND(MAX(temperature)::numeric, 1) AS \"Temp Máx\",\n  ROUND(AVG(temperature)::numeric, 1) AS \"Temp Media\",\n  ROUND(MIN(humidity)::numeric, 1) AS \"Hum Mín\",\n  ROUND(AVG(atmospheric_pressure)::numeric, 1) AS \"Pres Media\"\nFROM telemetries\nWHERE $__timeFilter(timestamp);",
          "refId": "A"
        }
      ],
      "title": "Resumen del Periodo",
      "type": "stat"
    },
    {
      "datasource": {
        "type": "grafana-postgresql-datasource",
        "uid": "${DS_POSTGRESQL}"
      },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "palette-classic" },
          "custom": {
            "axisBorderShow": false,
            "axisCenteredZero": false,
            "axisColorMode": "text",
            "axisPlacement": "auto",
            "drawStyle": "line",
            "fillOpacity": 15,
            "gradientMode": "opacity",
            "lineInterpolation": "smooth",
            "lineWidth": 2,
            "pointSize": 4,
            "showPoints": "auto",
            "spanNulls": false
          },
          "mappings": [],
          "thresholds": {
            "mode": "absolute",
            "steps": [{ "color": "green", "value": null }]
          }
        },
        "overrides": [
          {
            "matcher": { "id": "byName", "options": "temperature" },
            "properties": [
              { "id": "displayName", "value": "Temperatura" },
              { "id": "unit", "value": "celsius" },
              { "id": "custom.axisPlacement", "value": "left" },
              { "id": "color", "value": { "fixedColor": "orange", "mode": "fixed" } }
            ]
          },
          {
            "matcher": { "id": "byName", "options": "humidity" },
            "properties": [
              { "id": "displayName", "value": "Humedad Relativa" },
              { "id": "unit", "value": "percent" },
              { "id": "custom.axisPlacement", "value": "right" },
              { "id": "color", "value": { "fixedColor": "blue", "mode": "fixed" } }
            ]
          }
        ]
      },
      "gridPos": { "h": 8, "w": 14, "x": 0, "y": 5 },
      "id": 6,
      "options": {
        "legend": {
          "calcs": ["min", "max", "mean", "lastNotNull"],
          "displayMode": "table",
          "placement": "bottom",
          "showLegend": true
        },
        "tooltip": { "mode": "multi", "sort": "none" }
      },
      "targets": [
        {
          "datasource": {
            "type": "grafana-postgresql-datasource",
            "uid": "${DS_POSTGRESQL}"
          },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, temperature, humidity\nFROM telemetries\nWHERE $__timeFilter(timestamp)\nORDER BY timestamp DESC\nLIMIT 60;",
          "refId": "A"
        }
      ],
      "title": "Evolución Temperatura vs. Humedad",
      "type": "timeseries"
    },
    {
      "datasource": {
        "type": "grafana-postgresql-datasource",
        "uid": "${DS_POSTGRESQL}"
      },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "mappings": [],
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "green", "value": null },
              { "color": "yellow", "value": 30 },
              { "color": "red", "value": 38 }
            ]
          },
          "unit": "celsius"
        },
        "overrides": []
      },
      "gridPos": { "h": 8, "w": 10, "x": 14, "y": 5 },
      "id": 7,
      "options": {
        "basemap": {
          "config": {},
          "name": "Layer 0",
          "type": "default"
        },
        "controls": {
          "mouseWheelZoom": true,
          "showAttribution": true,
          "showDebug": false,
          "showMeasure": false,
          "showScale": true,
          "showZoom": true
        },
        "layers": [
          {
            "config": {
              "showLegend": true,
              "style": {
                "color": {
                  "field": "temperature",
                  "fixed": "dark-green"
                },
                "opacity": 0.9,
                "rotation": { "fixed": 0, "max": 360, "min": -360, "mode": "mod" },
                "size": { "fixed": 10, "max": 15, "min": 5 },
                "symbol": { "fixed": "img/icons/marker/circle.svg", "mode": "fixed" },
                "text": { "field": "device_id", "fixed": "", "mode": "field" },
                "textConfig": {
                  "fontSize": 12,
                  "offsetX": 0,
                  "offsetY": -16,
                  "textAlign": "center",
                  "textBaseline": "middle"
                }
              }
            },
            "location": {
              "latitude": "latitude",
              "longitude": "longitude",
              "mode": "coords"
            },
            "name": "Nodo Forestal",
            "tooltip": true,
            "type": "markers"
          }
        ],
        "tooltip": { "mode": "details" },
        "view": {
          "allLayers": true,
          "id": "coords",
          "lat": 40.416775,
          "lon": -3.70379,
          "zoom": 13
        }
      },
      "targets": [
        {
          "datasource": {
            "type": "grafana-postgresql-datasource",
            "uid": "${DS_POSTGRESQL}"
          },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, device_id, latitude, longitude, temperature, humidity\nFROM telemetries\nWHERE $__timeFilter(timestamp)\nORDER BY timestamp DESC\nLIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Ubicación y Estado Térmico del Nodo",
      "type": "geomap"
    },
    {
      "datasource": {
        "type": "grafana-postgresql-datasource",
        "uid": "${DS_POSTGRESQL}"
      },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "palette-classic" },
          "custom": {
            "axisPlacement": "auto",
            "drawStyle": "line",
            "fillOpacity": 12,
            "lineInterpolation": "smooth",
            "lineWidth": 2,
            "showPoints": "auto"
          },
          "mappings": []
        },
        "overrides": [
          {
            "matcher": { "id": "byName", "options": "illuminance" },
            "properties": [
              { "id": "displayName", "value": "Luz Visible (lx)" },
              { "id": "unit", "value": "lux" },
              { "id": "color", "value": { "fixedColor": "yellow", "mode": "fixed" } }
            ]
          },
          {
            "matcher": { "id": "byName", "options": "ir" },
            "properties": [
              { "id": "displayName", "value": "Infrarrojo (IR)" },
              { "id": "color", "value": { "fixedColor": "red", "mode": "fixed" } }
            ]
          },
          {
            "matcher": { "id": "byName", "options": "ratio_ir_luz" },
            "properties": [
              { "id": "displayName", "value": "Ratio IR / Luz" },
              { "id": "custom.axisPlacement", "value": "right" },
              { "id": "color", "value": { "fixedColor": "purple", "mode": "fixed" } }
            ]
          }
        ]
      },
      "gridPos": { "h": 8, "w": 12, "x": 0, "y": 13 },
      "id": 8,
      "options": {
        "legend": {
          "calcs": ["max", "lastNotNull"],
          "displayMode": "list",
          "placement": "bottom",
          "showLegend": true
        },
        "tooltip": { "mode": "multi", "sort": "none" }
      },
      "targets": [
        {
          "datasource": {
            "type": "grafana-postgresql-datasource",
            "uid": "${DS_POSTGRESQL}"
          },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT\n  timestamp,\n  illuminance,\n  ir,\n  ROUND((ir / NULLIF(illuminance, 0))::numeric, 2) AS ratio_ir_luz\nFROM telemetries\nWHERE $__timeFilter(timestamp)\nORDER BY timestamp DESC\nLIMIT 60;",
          "refId": "A"
        }
      ],
      "title": "Radiación Solar: Luz Visible vs. IR (Anomalía Térmica)",
      "type": "timeseries"
    },
    {
      "datasource": {
        "type": "grafana-postgresql-datasource",
        "uid": "${DS_POSTGRESQL}"
      },
      "fieldConfig": {
        "defaults": {
          "color": { "fixedColor": "super-light-green", "mode": "fixed" },
          "custom": {
            "drawStyle": "line",
            "fillOpacity": 15,
            "lineInterpolation": "smooth",
            "lineWidth": 2,
            "showPoints": "auto"
          },
          "unit": "pressurehpa"
        },
        "overrides": []
      },
      "gridPos": { "h": 8, "w": 6, "x": 12, "y": 13 },
      "id": 9,
      "options": {
        "legend": { "displayMode": "list", "placement": "bottom", "showLegend": false },
        "tooltip": { "mode": "single", "sort": "none" }
      },
      "targets": [
        {
          "datasource": {
            "type": "grafana-postgresql-datasource",
            "uid": "${DS_POSTGRESQL}"
          },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, atmospheric_pressure\nFROM telemetries\nWHERE $__timeFilter(timestamp)\nORDER BY timestamp DESC\nLIMIT 60;",
          "refId": "A"
        }
      ],
      "title": "Histórico de Presión Atmosférica",
      "type": "timeseries"
    },
    {
      "datasource": {
        "type": "grafana-postgresql-datasource",
        "uid": "${DS_POSTGRESQL}"
      },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "palette-classic" },
          "custom": {
            "pointSize": { "fixed": 6 },
            "show": "points"
          }
        },
        "overrides": [
          {
            "matcher": { "id": "byName", "options": "temperature" },
            "properties": [{ "id": "unit", "value": "celsius" }]
          },
          {
            "matcher": { "id": "byName", "options": "humidity" },
            "properties": [{ "id": "unit", "value": "percent" }]
          }
        ]
      },
      "gridPos": { "h": 8, "w": 6, "x": 18, "y": 13 },
      "id": 10,
      "options": {
        "dims": {
          "x": "temperature"
        },
        "legend": { "displayMode": "list", "placement": "bottom", "showLegend": false },
        "series": [
          {
            "color": { "fixedColor": "semi-dark-orange", "mode": "fixed" },
            "name": "Temp vs Hum",
            "x": "temperature",
            "y": "humidity"
          }
        ],
        "seriesMapping": "manual",
        "tooltip": { "mode": "single", "sort": "none" }
      },
      "targets": [
        {
          "datasource": {
            "type": "grafana-postgresql-datasource",
            "uid": "${DS_POSTGRESQL}"
          },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT temperature, humidity\nFROM telemetries\nWHERE $__timeFilter(timestamp)\nORDER BY timestamp DESC\nLIMIT 60;",
          "refId": "A"
        }
      ],
      "title": "Correlación Temp vs. Humedad",
      "type": "xychart"
    },
    {
      "datasource": {
        "type": "grafana-postgresql-datasource",
        "uid": "${DS_POSTGRESQL}"
      },
      "description": "Muestra las transiciones de estado calculadas por el estimador en Total.js Flow (Reto 4).",
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "custom": {
            "fillOpacity": 85,
            "lineWidth": 0
          },
          "mappings": [
            {
              "options": {
                "ALERTA": { "color": "red", "index": 2, "text": "ALERTA" },
                "NORMAL": { "color": "green", "index": 0, "text": "NORMAL" },
                "PRECAUCION": { "color": "yellow", "index": 1, "text": "PRECAUCIÓN" }
              },
              "type": "value"
            }
          ],
          "thresholds": {
            "mode": "absolute",
            "steps": [{ "color": "green", "value": null }]
          }
        },
        "overrides": []
      },
      "gridPos": { "h": 5, "w": 24, "x": 0, "y": 21 },
      "id": 11,
      "options": {
        "alignValue": "center",
        "legend": { "displayMode": "list", "placement": "bottom", "showLegend": true },
        "mergeValues": true,
        "rowHeight": 0.85,
        "showValue": "always",
        "tooltip": { "mode": "single", "sort": "none" }
      },
      "targets": [
        {
          "datasource": {
            "type": "grafana-postgresql-datasource",
            "uid": "${DS_POSTGRESQL}"
          },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, state\nFROM telemetries\nWHERE $__timeFilter(timestamp) AND state IS NOT NULL\nORDER BY timestamp DESC\nLIMIT 60;",
          "refId": "A"
        }
      ],
      "title": "Historial de Estados Cualitativos (Reto 4)",
      "type": "state-timeline"
    }
  ],
  "refresh": "5s",
  "schemaVersion": 39,
  "tags": ["iot", "grupo_03", "forestal"],
  "templating": { "list": [] },
  "time": { "from": "now-15m", "to": "now" },
  "timepicker": {
    "refresh_intervals": ["1s", "5s", "10s", "30s", "1m", "5m", "15m", "30m", "1h", "2h", "1d"]
  },
  "timezone": "Europe/Madrid",
  "title": "Vigilancia Ambiental Forestal - Grupo 03",
  "uid": "vigilancia-forestal-grupo-03",
  "version": 1,
  "weekStart": "monday"
}

[9:57] **+34 676 61 87 91:** WHERE "timestamp" BETWEEN $_timeFrom()::timestamptz AND$_timeTo()::timestamptz

[9:58] **victor cdia:** {
  "__inputs": [
    {
      "name": "DS_POSTGRESQL",
      "label": "PostgreSQL",
      "description": "Base de datos PostgreSQL / TimescaleDB del grupo 03",
      "type": "datasource",
      "pluginId": "postgres",
      "pluginName": "PostgreSQL"
    }
  ],
  "__requires": [
    {
      "type": "grafana",
      "id": "grafana",
      "name": "Grafana",
      "version": "10.0.0"
    },
    {
      "type": "datasource",
      "id": "postgres",
      "name": "PostgreSQL",
      "version": "1.0.0"
    }
  ],
  "annotations": {
    "list": []
  },
  "description": "Centro analítico de vigilancia ambiental forestal - Grupo 03 (márgenes de riesgo e histórico persistente)",
  "editable": true,
  "fiscalYearStartMonth": 0,
  "graphTooltip": 1,
  "id": null,
  "links": [],
  "liveNow": false,
  "panels": [
    {
      "collapsed": false,
      "gridPos": { "h": 1, "w": 24, "x": 0, "y": 0 },
      "id": 100,
      "title": "Resumen Ejecutivo y Estado en Vivo",
      "type": "row"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "mappings": [
            {
              "options": {
                "NORMAL": { "color": "green", "index": 0, "text": "NORMAL" },
                "PRECAUCION": { "color": "orange", "index": 1, "text": "PRECAUCIÓN" },
                "ALERTA": { "color": "red", "index": 2, "text": "ALERTA EXTREMA" }
              },
              "type": "value"
            }
          ],
          "thresholds": {
            "mode": "absolute",
            "steps": [{ "color": "blue", "value": null }]
          }
        },
        "overrides": []
      },
      "gridPos": { "h": 4, "w": 5, "x": 0, "y": 1 },
      "id": 1,
      "options": {
        "colorMode": "background",
        "graphMode": "none",
        "justifyMode": "center",
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^Estado$/",
          "values": false
        },
        "textMode": "value"
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT COALESCE(state, CASE WHEN temperature > 38 OR temperature < 5 OR humidity > 85 OR humidity < 15 OR atmospheric_pressure > 1500 OR atmospheric_pressure < 500 OR illuminance > 2000 OR ir > 12500 THEN 'ALERTA' WHEN temperature > 30 OR temperature < 10 OR humidity > 70 OR humidity < 25 OR atmospheric_pressure > 1200 OR atmospheric_pressure < 700 OR illuminance > 1000 OR ir > 900 THEN 'PRECAUCION' ELSE 'NORMAL' END) AS \"Estado\" FROM telemetries ORDER BY timestamp DESC LIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Estado del Puesto (grupo_03)",
      "type": "stat"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "fixedColor": "super-light-blue", "mode": "fixed" },
          "decimals": 0,
          "unit": "none"
        },
        "overrides": []
      },
      "gridPos": { "h": 2, "w": 5, "x": 0, "y": 5 },
      "id": 12,
      "options": {
        "colorMode": "value",
        "graphMode": "none",
        "justifyMode": "center",
        "orientation": "horizontal",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^Lecturas$/",
          "values": false
        },
        "textMode": "value"
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT COUNT(*) AS \"Lecturas\" FROM telemetries;",
          "refId": "A"
        }
      ],
      "title": "Total Lecturas Almacenadas",
      "type": "stat"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "decimals": 1,
          "max": 50,
          "min": 0,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "red", "value": null },
              { "color": "orange", "value": 5 },
              { "color": "green", "value": 10 },
              { "color": "orange", "value": 30 },
              { "color": "red", "value": 38 }
            ]
          },
          "unit": "celsius"
        },
        "overrides": []
      },
      "gridPos": { "h": 6, "w": 5, "x": 5, "y": 1 },
      "id": 2,
      "options": {
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^Temperatura$/",
          "values": false
        },
        "showThresholdLabels": true,
        "showThresholdMarkers": true
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, temperature AS \"Temperatura\" FROM telemetries ORDER BY timestamp DESC LIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Temperatura Actual",
      "type": "gauge"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "decimals": 1,
          "max": 100,
          "min": 0,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "red", "value": null },
              { "color": "orange", "value": 15 },
              { "color": "green", "value": 25 },
              { "color": "orange", "value": 70 },
              { "color": "red", "value": 85 }
            ]
          },
          "unit": "percent"
        },
        "overrides": []
      },
      "gridPos": { "h": 6, "w": 5, "x": 10, "y": 1 },
      "id": 3,
      "options": {
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "/^Humedad$/",
          "values": false
        },
        "showThresholdLabels": true,
        "showThresholdMarkers": true
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp, humidity AS \"Humedad\" FROM telemetries ORDER BY timestamp DESC LIMIT 1;",
          "refId": "A"
        }
      ],
      "title": "Humedad Relativa",
      "type": "gauge"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "decimals": 1,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "red", "value": null },
              { "color": "orange", "value": 500 },
              { "color": "green", "value": 700 },
              { "color": "orange", "value": 1200 },
              { "color": "red", "value": 1500 }
            ]
          },
          "unit": "pressurehpa"
        },
        "overrides": []
      },
      "gridPos": { "h": 6, "w": 3, "x": 15, "y": 1 },
      "id": 4,
      "options": {
        "colorMode": "background_solid",
        "graphMode": "area",
        "justifyMode": "center",
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "",
          "values": false
        },
        "textMode": "value"
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "time_series",
          "rawQuery": true,
          "rawSql": "SELECT * FROM (SELECT timestamp AS \"time\", atmospheric_pressure AS \"Presión\" FROM telemetries ORDER BY timestamp DESC LIMIT 100) sub ORDER BY \"time\" ASC;",
          "refId": "A"
        }
      ],
      "title": "Presión",
      "type": "stat"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "decimals": 0,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "green", "value": null },
              { "color": "orange", "value": 1000 },
              { "color": "red", "value": 2000 }
            ]
          },
          "unit": "lux"
        },
        "overrides": []
      },
      "gridPos": { "h": 6, "w": 3, "x": 18, "y": 1 },
      "id": 5,
      "options": {
        "colorMode": "background_solid",
        "graphMode": "area",
        "justifyMode": "center",
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "",
          "values": false
        },
        "textMode": "value"
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "time_series",
          "rawQuery": true,
          "rawSql": "SELECT * FROM (SELECT timestamp AS \"time\", illuminance AS \"Luz\" FROM telemetries ORDER BY timestamp DESC LIMIT 100) sub ORDER BY \"time\" ASC;",
          "refId": "A"
        }
      ],
      "title": "Luz Visible",
      "type": "stat"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "decimals": 0,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "green", "value": null },
              { "color": "orange", "value": 900 },
              { "color": "red", "value": 12500 }
            ]
          },
          "unit": "short"
        },
        "overrides": []
      },
      "gridPos": { "h": 6, "w": 3, "x": 21, "y": 1 },
      "id": 6,
      "options": {
        "colorMode": "background_solid",
        "graphMode": "area",
        "justifyMode": "center",
        "orientation": "auto",
        "reduceOptions": {
          "calcs": ["lastNotNull"],
          "fields": "",
          "values": false
        },
        "textMode": "value"
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "time_series",
          "rawQuery": true,
          "rawSql": "SELECT * FROM (SELECT timestamp AS \"time\", ir AS \"IR\" FROM telemetries ORDER BY timestamp DESC LIMIT 100) sub ORDER BY \"time\" ASC;",
          "refId": "A"
        }
      ],
      "title": "Radiación IR",
      "type": "stat"
    },
    {
      "collapsed": false,
      "gridPos": { "h": 1, "w": 24, "x": 0, "y": 7 },
      "id": 101,
      "title": "Evolución de Estados y Zonas de Riesgo (Temperatura y Humedad)",
      "type": "row"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "custom": {
            "fillOpacity": 85,
            "lineWidth": 0
          },
          "mappings": [
            {
              "options": {
                "NORMAL": { "color": "green", "index": 0, "text": "NORMAL" },
                "PRECAUCION": { "color": "orange", "index": 1, "text": "PRECAUCIÓN" },
                "ALERTA": { "color": "red", "index": 2, "text": "ALERTA" }
              },
              "type": "value"
            }
          ],
          "thresholds": {
            "mode": "absolute",
            "steps": [{ "color": "green", "value": null }]
          }
        },
        "overrides": []
      },
      "gridPos": { "h": 4, "w": 24, "x": 0, "y": 8 },
      "id": 13,
      "options": {
        "alignValue": "center",
        "legend": { "displayMode": "list", "placement": "bottom", "showLegend": true },
        "mergeValues": true,
        "rowHeight": 0.85,
        "showValue": "auto",
        "tooltip": { "mode": "single", "sort": "none" }
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "table",
          "rawQuery": true,
          "rawSql": "SELECT timestamp AS \"time\", COALESCE(state, CASE WHEN temperature > 38 OR temperature < 5 OR humidity > 85 OR humidity < 15 OR atmospheric_pressure > 1500 OR atmospheric_pressure < 500 OR illuminance > 2000 OR ir > 12500 THEN 'ALERTA' WHEN temperature > 30 OR temperature < 10 OR humidity > 70 OR humidity < 25 OR atmospheric_pressure > 1200 OR atmospheric_pressure < 700 OR illuminance > 1000 OR ir > 900 THEN 'PRECAUCION' ELSE 'NORMAL' END) AS \"Estado\" FROM telemetries ORDER BY timestamp ASC;",
          "refId": "A"
        }
      ],
      "title": "Histórico Continuo de Estado del Puesto",
      "type": "state-timeline"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "custom": {
            "axisLabel": "°C",
            "drawStyle": "line",
            "fillOpacity": 22,
            "gradientMode": "scheme",
            "lineInterpolation": "smooth",
            "lineWidth": 2,
            "showPoints": "never",
            "thresholdsStyle": { "mode": "dashed+area" }
          },
          "softMax": 35,
          "softMin": 8,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "red", "value": null },
              { "color": "orange", "value": 5 },
              { "color": "green", "value": 10 },
              { "color": "orange", "value": 30 },
              { "color": "red", "value": 38 }
            ]
          },
          "unit": "celsius"
        },
        "overrides": []
      },
      "gridPos": { "h": 8, "w": 12, "x": 0, "y": 12 },
      "id": 7,
      "options": {
        "legend": { "calcs": ["min", "mean", "max", "lastNotNull"], "displayMode": "table", "placement": "bottom" },
        "tooltip": { "mode": "single", "sort": "none" }
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "time_series",
          "rawQuery": true,
          "rawSql": "SELECT timestamp AS \"time\", temperature AS \"Temperatura\" FROM telemetries ORDER BY timestamp ASC;",
          "refId": "A"
        }
      ],
      "title": "Temperatura — Histórico y Bandas de Alerta (5 / 10 / 30 / 38 °C)",
      "type": "timeseries"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "custom": {
            "axisLabel": "%",
            "drawStyle": "line",
            "fillOpacity": 22,
            "gradientMode": "scheme",
            "lineInterpolation": "smooth",
            "lineWidth": 2,
            "showPoints": "never",
            "thresholdsStyle": { "mode": "dashed+area" }
          },
          "softMax": 80,
          "softMin": 20,
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "red", "value": null },
              { "color": "orange", "value": 15 },
              { "color": "green", "value": 25 },
              { "color": "orange", "value": 70 },
              { "color": "red", "value": 85 }
            ]
          },
          "unit": "percent"
        },
        "overrides": []
      },
      "gridPos": { "h": 8, "w": 12, "x": 12, "y": 12 },
      "id": 8,
      "options": {
        "legend": { "calcs": ["min", "mean", "max", "lastNotNull"], "displayMode": "table", "placement": "bottom" },
        "tooltip": { "mode": "single", "sort": "none" }
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "time_series",
          "rawQuery": true,
          "rawSql": "SELECT timestamp AS \"time\", humidity AS \"Humedad\" FROM telemetries ORDER BY timestamp ASC;",
          "refId": "A"
        }
      ],
      "title": "Humedad Relativa — Histórico y Bandas de Alerta (15 / 25 / 70 / 85 %)",
      "type": "timeseries"
    },
    {
      "collapsed": false,
      "gridPos": { "h": 1, "w": 24, "x": 0, "y": 20 },
      "id": 102,
      "title": "Análisis de Riesgo de Incendio y Geolocalización",
      "type": "row"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "custom": {
            "drawStyle": "line",
            "fillOpacity": 10,
            "lineInterpolation": "smooth",
            "lineWidth": 2,
            "showPoints": "never"
          }
        },
        "overrides": [
          {
            "matcher": { "id": "byName", "options": "Temperatura" },
            "properties": [
              { "id": "unit", "value": "celsius" },
              { "id": "color", "value": { "fixedColor": "semi-dark-orange", "mode": "fixed" } },
              { "id": "custom.axisPlacement", "value": "left" },
              { "id": "custom.axisLabel", "value": "Temperatura (°C)" }
            ]
          },
          {
            "matcher": { "id": "byName", "options": "Humedad" },
            "properties": [
              { "id": "unit", "value": "percent" },
              { "id": "color", "value": { "fixedColor": "light-blue", "mode": "fixed" } },
              { "id": "custom.axisPlacement", "value": "right" },
              { "id": "custom.axisLabel", "value": "Humedad (%)" }
            ]
          }
        ]
      },
      "gridPos": { "h": 8, "w": 16, "x": 0, "y": 21 },
      "id": 9,
      "options": {
        "legend": { "calcs": ["min", "mean", "max", "lastNotNull"], "displayMode": "table", "placement": "bottom" },
        "tooltip": { "mode": "multi", "sort": "none" }
      },
      "targets": [
        {
          "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
          "editorMode": "code",
          "format": "time_series",
          "rawQuery": true,
          "rawSql": "SELECT timestamp AS \"time\", temperature AS \"Temperatura\", humidity AS \"Humedad\" FROM telemetries ORDER BY timestamp ASC;",
          "refId": "A"
        }
      ],
      "title": "Correlación Térmica: Temperatura vs. Humedad (divergencia = riesgo)",
      "type": "timeseries"
    },
    {
      "datasource": { "type": "postgres", "uid": "${DS_POSTGRESQL}" },
      "fieldConfig": {
        "defaults": {
          "color": { "mode": "thresholds" },
          "thresholds": {
            "mode": "absolute",
            "steps": [
              { "color": "green", "value": null },
              { "color": "orange", "value": 30 },
              { "color": "red", "value": 38 }
            ]
          }
        },
        "overrides": []
      },
      "gridPos": { "h": 8, "w": 8, "x": 16, "y": 21 },
      "id": 10,
      "options": {
        "basemap": { "name": "Layer 0", "type": "default" },
        "controls": { "mouseWheelZoom": true, "showAttribution": true, "showScale": true, "showZoom": true },
        "layers": [
          {
            "config": {
              "showLegend": true,
              "style": {
                "color": { "field": "temperature", "fixed": "green" },
                "opacity": 0.9,
                "size": { "fixed": 11 },
                "symbol": { "fixed": "img/icons/marker/circle.svg", "mode": "fixed" }
              }

[10:02] **victor cdia:** [Documento] dashboard_forestal_grupo03_analitico.json

[10:13] **victor cdia:** https://grafana.iot.etsisi.upm.es/goto/snknq6?orgId=org-5

[10:19] **+34 676 61 87 91:** 9022398559:AAFBVyys13h7IBLyZysiJkbF0AJUOCDhdOQ

[10:21] **+34 676 61 87 91:** https://t.me/IoT_26_grupo_03_bot

[10:28] **victor cdia:** // === CONFIGURACIÓN ===
const COOLDOWN_MS = 60 * 1000; // Tiempo mínimo entre recordatorios (60 s). Sube a 300000 para 5 min.
const CHAT_ID = 'PON_AQUI_TU_CHAT_ID'; // Solo necesario si tu nodo Telegram pide JSON { chat_id, text }

// 1. Leer el JSON recibido desde MQTT Subscriber
let msg = data.message;
if (typeof msg === 'string') {
    try { msg = JSON.parse(msg); } catch (e) { return; }
}

const temp = Number(msg.temperature);
const hum  = Number(msg.humidity);
const pres = Number(msg.atmosphericPressure);
const vis  = Number(msg.illuminance);
const ir   = Number(msg.ir);

// 2. Evaluar umbrales (mismos márgenes que el LCD + riesgo combinado)
let state = 'NORMAL';
let color = 'VERDE';
let motivos = [];

// Nivel ROJO (ALERTA)
if (temp >= 32 && hum <= 30)   motivos.push('Riesgo extremo de incendio (T>=32C y H<=30%)');
if (temp > 38 || temp < 5)     motivos.push('Temperatura extrema: ' + temp + ' C');
if (hum > 85 || hum < 15)      motivos.push('Humedad extrema: ' + hum + ' %');
if (pres > 1500 || pres < 500) motivos.push('Presion extrema: ' + pres + ' hPa');
if (vis > 2000)                motivos.push('Luz visible extrema: ' + vis + ' lx');
if (ir > 12500)                motivos.push('Radiacion IR extrema: ' + ir);

if (motivos.length > 0) {
    state = 'ALERTA';
    color = 'ROJO';
} else {
    // Nivel AMARILLO (PRECAUCION)
    if (temp >= 28 && hum <= 40)   motivos.push('Ambiente calido y seco (T>=28C y H<=40%)');
    if (temp > 30 || temp < 10)    motivos.push('Aviso de temperatura: ' + temp + ' C');
    if (hum > 70 || hum < 25)      motivos.push('Aviso de humedad: ' + hum + ' %');
    if (pres > 1200 || pres < 700) motivos.push('Aviso de presion: ' + pres + ' hPa');
    if (vis > 1000)                motivos.push('Luz visible elevada: ' + vis + ' lx');
    if (ir > 900)                  motivos.push('Radiacion IR elevada: ' + ir);

    if (motivos.length > 0) {
        state = 'PRECAUCION';
        color = 'AMARILLO';
    }
}

const reason = motivos.length > 0 ? motivos.join(' | ') : 'Condiciones ambientales estables';

// 3. Output 1 -> Guardar siempre en PostgreSQL
const registro = Object.assign({}, msg, { state: state, reason: reason });
send(1, registro);

// 4. Memoria de estado entre mensajes (anti-saturación)
if (!global.alertaGrupo03) {
    global.alertaGrupo03 = {
        ultimoEstado: 'NORMAL',
        ultimoAvisoMs: 0
    };
}

const ahora = Date.now();
const estadoAnterior = global.alertaGrupo03.ultimoEstado;
const haCambiado = (state !== estadoAnterior);

// 5. Output 2 -> Publicar evento derivado en MQTT si cambia el estado
if (haCambiado) {
    send(2, {
        topic: 'iot/grupo_03/pfa/event',
        message: {
            device_id: msg.device_id,
            timestamp: msg.timestamp,
            previous_state: estadoAnterior,
            state: state,
            reason: reason
        }
    });
}

// 6. Output 3 -> Enviar aviso por Telegram si está en AMARILLO o ROJO
const esAmarilloORojo = (state === 'PRECAUCION' || state === 'ALERTA');
const pasoCooldown = (ahora - global.alertaGrupo03.ultimoAvisoMs) >= COOLDOWN_MS;

if (esAmarilloORojo && (haCambiado || pasoCooldown)) {
    const icono = (state === 'ALERTA') ? '🔴 ALERTA (ROJO)' : '🟡 PRECAUCION (AMARILLO)';
    const texto =
        icono + '\n' +
        'Nodo: ' + msg.device_id + '\n' +
        'Motivo: ' + reason + '\n' +
        'Temp: ' + temp + ' C | Hum: ' + hum + ' %\n' +
        'Presion: ' + pres + ' hPa | Luz: ' + vis + ' lx | IR: ' + ir + '\n' +
        'Hora: ' + msg.timestamp;

    // Opción A (nodo Telegram Sender que recibe JSON):
    send(3, {
        chat_id: CHAT_ID,
        text: texto
    });

    // Opción B: si tu nodo Telegram ya tiene el Chat ID configurado dentro y solo acepta texto,
    // comenta el send(3, {...}) de arriba y descomenta la siguiente línea:
    // send(3, texto);

    global.alertaGrupo03.ultimoAvisoMs = ahora;
}

// Actualizar estado guardado
global.alertaGrupo03.ultimoEstado = state;

[10:33] **victor cdia:** [Imagen]

[10:40] **victor cdia:** {"type":"copied_components","flowstreamid":"fIk6zbk1cH61f","items":[{"id":"imwxbm8f6","component":"print","name":"print","config":{},"inputs":[{"id":"input","name":"Input"}],"outputs":null,"connections":{},"template":null,"html":"<header><i class='ti ti-print'></i>Print<button class='exec button' data-exec='FUNC.trigger'>Clear</button></header>\n<main><ui-component name=\"objecttree\" path='!flow.status.imwxbm8f6' config='exec:FUNC.printjson_click' class='selectable'></ui-component></main>\n<footer>Data Logger</footer>\n","x":824.47265625,"y":475.48828125,"$inputs":false,"$outputs":false}]}

[10:42] **victor cdia:** // Extrae texto y chat_id de forma compatible con los distintos formatos de Telegram
const text = String(
    data.text ||
    (data.message && data.message.text) ||
    ''
).trim();

const chatId =
    data.chat_id ||
    (data.chat && data.chat.id) ||
    (data.message && data.message.chat && data.message.chat.id);

// Solo continúa si el usuario escribe /start (o /start@tu_bot en un grupo)
if (text.startsWith('/start')) {
    if (chatId) {
        global.telegramChatIdGrupo03 = chatId;
    }
    send(1, { ok: true });
}

[10:44] **victor cdia:** // Librerías 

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
  } else if (gas > 0 && gas < 50000) {
    nivelAlerta = 2; tituloAlerta = "EXTREMO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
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
    } else if (gas > 500 && gas < 100000) {
      nivelAlerta = 1; tituloAlerta = "AVISO: GAS VOC"; valorAlerta = String((int)gas) + " Ohm";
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

[10:53] **victor cdia:** [Documento] FLOw.js:

[10:53] **victor cdia:** grafana: https://grafana.iot.etsisi.upm.es/goto/shrsmj?orgId=org-5

[18:37] **Tú:** Hay una carpeta con todos los archivos ya puestos? Para entregarlos los metemos en un docker?

[18:37] **Tú:** para ir cumpliendo los entregables asi mas ordenado

[18:37] **Tú:** queda hacer un esquemilla para la ficha tecnica, y bueno hacerla bien

---

## 4 de diciembre de 2026

[10:29] **victor cdia:** t.me/IoT_26_grupo_03_bot

[11:20] **victor cdia:** [Imagen]

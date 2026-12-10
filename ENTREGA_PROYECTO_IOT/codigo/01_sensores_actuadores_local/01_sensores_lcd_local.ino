/*
 * Vigilancia Ambiental Forestal - Grupo 03
 * Fase 01 (Reto 1): Lectura local en bus I2C y semaforo en LCD RGB 16x2.
 * Umbrales sincronizados con el firmware final (nodo_vigilancia_forestal_final.ino).
 */

#include <Arduino.h>
#include <Wire.h>
#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

#define I2C_ADDR uint8_t(0x76)
rgb_lcd lcd;
Seeed_BME680 bme680(I2C_ADDR);
Si115X si1151;

const unsigned long REFRESH_PERIOD = 2000;
unsigned long lastRefresh = 0;

void actualizarLecturaLocal() {
  bme680.read_sensor_data();
  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0;
  float gas  = bme680.sensor_result_value.gas;

  uint16_t ir  = si1151.ReadIR();
  uint16_t vis = si1151.ReadVisible();

  Serial.printf("T:%.1f C | H:%.1f %% | P:%.1f hPa | Gas:%.0f | Vis:%u lx | IR:%u\n",
                temp, hum, pres, gas, vis, ir);

  int nivelAlerta = 0;
  String tituloAlerta = "";
  String valorAlerta = "";

  // Valores extremos (Alerta Roja)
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

  // Valores intermedios (Alerta Amarilla)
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

  char bufferL1[17];
  char bufferL2[17];

  if (nivelAlerta == 2) {
    lcd.setRGB(255, 0, 0);
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", tituloAlerta.c_str());
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", valorAlerta.c_str());
  } else if (nivelAlerta == 1) {
    lcd.setRGB(255, 180, 0);
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", tituloAlerta.c_str());
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", valorAlerta.c_str());
  } else {
    lcd.setRGB(0, 255, 0);
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "ESTADO: NORMAL");
    snprintf(bufferL2, sizeof(bufferL2), "T:%.1fC H:%.0f%%", temp, hum);
  }

  lcd.setCursor(0, 0);
  lcd.print(bufferL1);
  lcd.setCursor(0, 1);
  lcd.print(bufferL2);
}

void setup() {
  Serial.begin(115200);
  Wire.begin(8, 9);

  lcd.begin(16, 2);
  lcd.setRGB(0, 150, 255);
  lcd.clear();

  bme680.init();
  si1151.Begin();
}

void loop() {
  unsigned long now = millis();
  if (now - lastRefresh >= REFRESH_PERIOD) {
    lastRefresh = now;
    actualizarLecturaLocal();
  }
}

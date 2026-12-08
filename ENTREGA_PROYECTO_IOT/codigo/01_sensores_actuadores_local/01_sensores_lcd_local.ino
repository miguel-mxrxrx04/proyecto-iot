/*
 * Vigilancia Ambiental Forestal — Grupo 03
 * Fase 01 (Reto 1): Validacion autonoma en banco del bus I2C y LCD RGB 16x2 sin red.
 *
 * Hardware: ESP32-S3-DevKitC-1-N32R16V (SDA = GPIO 8, SCL = GPIO 9),
 * Grove BME680 (0x76), Grove Sunlight Si115X (0x53), Grove LCD RGB 16x2 (0x3E).
 */

#include <Arduino.h>
#include <Wire.h>
#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

constexpr uint8_t BME680_I2C_ADDR = 0x76;
constexpr uint8_t I2C_SDA_PIN     = 8;
constexpr uint8_t I2C_SCL_PIN     = 9;

rgb_lcd      lcd;
Seeed_BME680 bme680(BME680_I2C_ADDR);
Si115X       si1151;

void setup() {
  Serial.begin(115200);
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

  lcd.begin(16, 2);
  lcd.setRGB(0, 150, 255);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("INICIANDO NODO..");
  delay(500);

  if (!bme680.init()) {
    Serial.println("[I2C ERROR] Fallo al inicializar Grove BME680 (0x76)");
  }
  if (!si1151.Begin()) {
    Serial.println("[I2C ERROR] Fallo al inicializar Grove Sunlight Si115X (0x53)");
  }
}

void loop() {
  if (bme680.read_sensor_data() != 0) {
    Serial.println("[I2C ERROR] Lectura fallida en BME680");
    delay(2000);
    return;
  }

  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0f;
  float gas  = bme680.sensor_result_value.gas;

  uint16_t ir  = si1151.ReadIR();
  uint16_t vis = si1151.ReadVisible();

  Serial.printf("Temp: %.1f C | Hum: %.1f %% | Pres: %.1f hPa | Gas: %.0f Ohm | Vis: %u lx | IR: %u\n",
                temp, hum, pres, gas, vis, ir);

  int nivelAlerta = 0;
  char bufferL1[17] = "ESTADO: NORMAL  ";
  char bufferL2[17] = "";

  if (temp >= 32.0f && hum <= 30.0f) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "ALERTA INCENDIO");
    snprintf(bufferL2, sizeof(bufferL2), "T:%.1fC H:%.0f%%    ", temp, hum);
  } else if (temp > 38.0f || temp < 5.0f) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: TEMP");
    snprintf(bufferL2, sizeof(bufferL2), "%.1f C          ", temp);
  } else if (hum > 85.0f || hum < 15.0f) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: HUMEDAD");
    snprintf(bufferL2, sizeof(bufferL2), "%.1f %%          ", hum);
  } else if (pres > 1500.0f || pres < 500.0f) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: PRESION");
    snprintf(bufferL2, sizeof(bufferL2), "%.1f hPa        ", pres);
  } else if (vis > 2000) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: LUZ VIS");
    snprintf(bufferL2, sizeof(bufferL2), "%u lx           ", vis);
  } else if (ir > 12500) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: LUZ IR");
    snprintf(bufferL2, sizeof(bufferL2), "%u              ", ir);
  } else if ((temp >= 28.0f && hum <= 40.0f) || temp > 30.0f || temp < 10.0f) {
    nivelAlerta = 1;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: TEMPERAT.");
    snprintf(bufferL2, sizeof(bufferL2), "T:%.1fC H:%.0f%%    ", temp, hum);
  } else if (hum > 70.0f || hum < 25.0f) {
    nivelAlerta = 1;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: HUMEDAD");
    snprintf(bufferL2, sizeof(bufferL2), "%.1f %%          ", hum);
  } else if (pres > 1200.0f || pres < 700.0f) {
    nivelAlerta = 1;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: PRESION");
    snprintf(bufferL2, sizeof(bufferL2), "%.1f hPa        ", pres);
  } else if (vis > 1000 || ir > 900) {
    nivelAlerta = 1;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: RADIACION");
    snprintf(bufferL2, sizeof(bufferL2), "V:%u IR:%u      ", vis, ir);
  } else {
    snprintf(bufferL2, sizeof(bufferL2), "T:%.1fC H:%.0f%%    ", temp, hum);
  }

  if (nivelAlerta == 2)      lcd.setRGB(255, 0, 0);
  else if (nivelAlerta == 1) lcd.setRGB(255, 180, 0);
  else                       lcd.setRGB(0, 255, 0);

  lcd.setCursor(0, 0);
  lcd.print(bufferL1);
  lcd.setCursor(0, 1);
  lcd.print(bufferL2);

  delay(2000);
}

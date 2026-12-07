/**
 * Proyecto Fin de Asignatura — Vigilancia Ambiental Forestal (Grupo 03)
 * Fase 01 (Reto 1): Adquisición local I2C e interfaz LCD RGB 16x2 sin red.
 *
 * Hardware:
 *   - ESP32-S3-DevKitC-1-N32R16V (I2C: SDA = GPIO 8, SCL = GPIO 9)
 *   - Grove BME680 (0x76)
 *   - Grove Sunlight Sensor v2.0 - Si115X (0x53)
 *   - Grove LCD RGB Backlight 16x2 (0x3E / RGB)
 *
 * Versión extraída y depurada del desarrollo del grupo (15/10/2026).
 */

#include <Arduino.h>
#include <Wire.h>
#include <rgb_lcd.h>
#include <seeed_bme680.h>
#include <Si115X.h>

#define BME680_I2C_ADDR uint8_t(0x76)
constexpr uint8_t I2C_SDA_PIN = 8;
constexpr uint8_t I2C_SCL_PIN = 9;

rgb_lcd lcd;
Seeed_BME680 bme680(BME680_I2C_ADDR);
Si115X si1151;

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
    Serial.println("[ERROR] No se pudo inicializar Grove BME680 (0x76)");
  }
  if (!si1151.Begin()) {
    Serial.println("[ERROR] No se pudo inicializar Grove Sunlight Si115X");
  }
}

void loop() {
  // 1. Lectura Grove BME680
  if (bme680.read_sensor_data()) {
    Serial.println("[ERROR] Fallo en lectura de BME680");
    delay(2000);
    return;
  }

  float temp = bme680.sensor_result_value.temperature;
  float hum  = bme680.sensor_result_value.humidity;
  float pres = bme680.sensor_result_value.pressure / 100.0f; // Pa -> hPa
  float gas  = bme680.sensor_result_value.gas;

  // 2. Lectura Grove Sunlight Sensor v2.0 (una sola lectura por ciclo)
  uint16_t ir  = si1151.ReadIR();
  uint16_t vis = si1151.ReadVisible();

  // Diagnóstico por consola serie (R3)
  Serial.printf("Temp: %.1f C | Hum: %.1f %% | Pres: %.1f hPa | Gas: %.0f Ohm | Vis: %u | IR: %u\n",
                temp, hum, pres, gas, vis, ir);

  // 3. Evaluación local de 3 estados (0: Normal/Verde, 1: Aviso/Amarillo, 2: Extremo/Rojo)
  int nivelAlerta = 0;
  char bufferL1[17] = "ESTADO: NORMAL  ";
  char bufferL2[17] = "";

  // Nivel 2: Extremo (Rojo)
  if (temp > 38.0f || temp < 5.0f) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: TEMP");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", (String(temp, 1) + " C").c_str());
  } else if (hum > 85.0f || hum < 15.0f) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: HUMEDAD");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", (String(hum, 1) + " %").c_str());
  } else if (gas > 0 && gas < 50000.0f) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: GAS VOC");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", (String((int)gas) + " Ohm").c_str());
  } else if (pres > 1050.0f || pres < 950.0f) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: PRESION");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", (String(pres, 1) + " hPa").c_str());
  } else if (vis > 2500) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: LUZ VIS");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", (String(vis) + " lx").c_str());
  } else if (ir > 1800) {
    nivelAlerta = 2;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "EXTREMO: LUZ IR");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", String(ir).c_str());
  }
  // Nivel 1: Aviso (Amarillo)
  else if (temp > 30.0f || temp < 15.0f) {
    nivelAlerta = 1;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: TEMPERAT.");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", (String(temp, 1) + " C").c_str());
  } else if (hum > 70.0f || hum < 25.0f) {
    nivelAlerta = 1;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: HUMEDAD");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", (String(hum, 1) + " %").c_str());
  } else if (gas > 0 && gas < 100000.0f) {
    nivelAlerta = 1;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: GAS VOC");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", (String((int)gas) + " Ohm").c_str());
  } else if (pres > 1030.0f || pres < 980.0f) {
    nivelAlerta = 1;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: PRESION");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", (String(pres, 1) + " hPa").c_str());
  } else if (vis > 1200) {
    nivelAlerta = 1;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: LUZ VIS");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", (String(vis) + " lx").c_str());
  } else if (ir > 900) {
    nivelAlerta = 1;
    snprintf(bufferL1, sizeof(bufferL1), "%-16s", "AVISO: LUZ IR");
    snprintf(bufferL2, sizeof(bufferL2), "%-16s", String(ir).c_str());
  } else {
    snprintf(bufferL2, sizeof(bufferL2), "T:%.1fC H:%.0f%%    ", temp, hum);
  }

  // 4. Actualización de retroiluminación RGB y texto 16x2 (R2)
  if (nivelAlerta == 2)      lcd.setRGB(255, 0, 0);   // Rojo
  else if (nivelAlerta == 1) lcd.setRGB(255, 180, 0); // Amarillo
  else                       lcd.setRGB(0, 255, 0);   // Verde

  lcd.setCursor(0, 0);
  lcd.print(bufferL1);
  lcd.setCursor(0, 1);
  lcd.print(bufferL2);

  delay(2000);
}

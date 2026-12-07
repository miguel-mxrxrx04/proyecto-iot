# Fase 01: Sensores y Actuadores Locales (Reto 1 — Requisitos R1, R2, R3)

## Evolución cronológica extraída del chat
1. **01/10/2026 (`MSG #41`):** Prototipo inicial en bus I2C (`SDA=9`, `SCL=6`) con `Adafruit_BME680` y `BH1750` (`0x23`). Descartado al cambiar al kit oficial Grove.
2. **07/10/2026 (`MSG #67`):** Prueba unitaria de pantalla LCD en simulador (`LiquidCrystal_I2C` en `0x27`, pines `5/4`).
3. **15/10/2026 (`MSG #69`):** Primera integración del hardware definitivo en bus I2C estándar del `ESP32-S3-DevKitC-1` (`SDA=GPIO8`, `SCL=GPIO9`): `seeed_bme680.h` (`0x76`), `Si115X.h` (`0x53`) y `rgb_lcd.h` (`0x3E` / RGB).
4. **15/10/2026 (`MSG #72` — Versión definitiva de la Fase 1):** Añade evaluación local de 3 estados cualitativos (**Verde: Normal**, **Amarillo: Aviso**, **Rojo: Extremo**) sobre temperatura, humedad, presión, resistencia de gas VOC, luz visible e IR, con formateo fijo de 16 caracteres (`snprintf`) en la pantalla LCD RGB 16×2 y salida de diagnóstico por consola serie.

## Archivo incluido
- `01_sensores_lcd_local.ino`: Firmware autónomo sin red para validación en banco del hardware del **Reto 1**.

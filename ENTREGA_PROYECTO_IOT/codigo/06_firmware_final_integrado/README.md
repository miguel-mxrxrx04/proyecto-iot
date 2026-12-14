# Fase 06: Firmware Final Integrado (`ESP32-S3-DevKitC-1`)

Firmware definitivo `nodo_vigilancia_forestal.ino` del nodo `grupo_03` (`SDA = GPIO 8`, `SCL = GPIO 9`, muestreo no bloqueante cada `2000 ms` con `millis()`, SNTP `hora.roa.es`, topics `iot/grupo_03/pfa/telemetry` y `iot/grupo_03/pfa/test`).

## Placa y librerias requeridas (Arduino IDE)
- Placa: `ESP32S3 Dev Module` (`ESP32-S3-DevKitC-1`, `USB CDC On Boot: Enabled`, Monitor Serie `115200 baudios`).
- Librerias: `WiFi.h` y `Wire.h` (core ESP32), `PubSubClient`, `ArduinoJson` (v7), `Grove - LCD RGB Backlight` (`rgb_lcd.h`), `Seeed_BME680` (`seeed_bme680.h`) y `Grove - Sunlight Sensor` (`Si115X.h`).

## Pasos de configuracion y compilacion
1. Copiar o renombrar `secrets.example.h` a `secrets.h` dentro de esta misma carpeta (`06_firmware_final_integrado/`).
2. Completar en `secrets.h` las constantes locales `SECRET_WIFI_SSID` y `SECRET_WIFI_PASSWORD` (no incluir `secrets.h` en entregas ni en git).
3. Abrir `nodo_vigilancia_forestal.ino` en Arduino IDE (si el IDE solicita crear carpeta homonima, aceptar o renombrar la carpeta local), seleccionar el puerto USB de la placa `ESP32-S3` y pulsar **Verificar / Subir**.
